#include <cstdarg>
#include <filesystem>
#include <iostream>
#include <utility>

#include "LuaManager.h"
#include "LuaDefs.h"
#include "LuaFormatter.h"

namespace
{
// 暂时设置Lua目录
 const std::string LUADIR = R"(.\Lua)";

// 预估的最大并发 runtime 数量：Init 时一次性创建，运行期不再增长
const int nLuaState = 1;

int GetDirFileNames(const std::string& dir,
                    std::vector<std::string>& subdirs,
                    std::vector<std::string>& filenames)
{
    namespace fs = std::filesystem;

    fs::path path(dir);
    if (!fs::exists(path))
        return -1;

    for (const fs::directory_entry& entry : fs::directory_iterator(path))
    {
        if (entry.is_regular_file())
        {
            filenames.push_back(entry.path().generic_string());  // 通用字符串转换
        }
        else if (entry.is_directory())
        {
            subdirs.push_back(entry.path().generic_string());
            GetDirFileNames(entry.path().generic_string(), subdirs, filenames);
        }
    }

    return static_cast<int>(filenames.size());
}
}  // namespace

LuaManager::LuaManager()
{
}

LuaManager::~LuaManager()
{
}

/*************** 日志 ***************/

void LuaManager::Log(int level, const std::string& message)
{
    LogCB cb = m_cbLog.load(std::memory_order_acquire);

    if (cb != nullptr)
    {
        cb(level, message);
    }
    else
    {
        // 没有设置回调时的兜底输出，避免空指针崩溃
        std::cout << message << std::endl;
    }
}

void LuaManager::WriteBroadcastLog(int logType, const char* fmt, ...)
{
    char buff[1024]{0};

    va_list args;
    va_start(args, fmt);
    vsnprintf(buff, sizeof(buff), fmt, args);
    va_end(args);

    buff[sizeof(buff) - 1] = 0;
    Log(logType, buff);
}

/*************** 生命周期 ***************/

int LuaManager::Init()
{
    std::lock_guard<std::mutex> lk(m_mutexLuaState);

    // 已经初始化过，直接返回，避免重复创建
    if (!m_vecLuaState.empty())
        return RET_SUCCESS;

    if (nLuaState <= 0)
    {
        Log(LOGTYPE, "LuaManager::Init failed: invalid runtime count");
        return RET_FAILED;
    }

    // 获取lua目录下面的所有lua文件和子目录
    std::vector<std::string> dirs;
    std::vector<std::string> files;

    if (GetDirFileNames(LUADIR, dirs, files) < 0)
    {
        Log(LOGTYPE, "LuaManager::Init failed: cannot scan " + LUADIR);
        return RET_FAILED;
    }

    m_vPacketPaths = std::move(dirs);
    m_vecLuaFile = std::move(files);

    return CreateRuntimePoolLocked() ? RET_SUCCESS : RET_FAILED;
}

int LuaManager::Reset()
{
    std::lock_guard<std::mutex> lk(m_mutexLuaState);

    for (const auto& runtime : m_vecLuaState)
    {
        if (runtime.use_count() != 1)
        {
            Log(LOGTYPE, "LuaManager::Reset failed: lua runtime is busy");
            return RET_FAILED;
        }
    }

    return CreateRuntimePoolLocked() ? RET_SUCCESS : RET_FAILED;
}

int LuaManager::Reload()
{
    std::vector<std::string> dirs;
    std::vector<std::string> files;
    if (GetDirFileNames(LUADIR, dirs, files) < 0)
    {
        Log(LOGTYPE, "LuaManager::Reload failed: cannot scan " + LUADIR);
        return RET_FAILED;
    }

    std::lock_guard<std::mutex> lk(m_mutexLuaState);

    for (const auto& runtime : m_vecLuaState)
    {
        if (runtime.use_count() != 1)
        {
            Log(LOGTYPE, "LuaManager::Reload failed: lua runtime is busy");
            return RET_FAILED;
        }
    }

    m_vPacketPaths = std::move(dirs);
    m_vecLuaFile = std::move(files);

    return CreateRuntimePoolLocked() ? RET_SUCCESS : RET_FAILED;
}

int LuaManager::InterruptLuaExecute(const std::string& filename)
{
    (void)filename;
    return RET_SUCCESS;
}

/*************** runtime 池 ***************/

bool LuaManager::CreateRuntimePoolLocked()
{
    m_vecLuaState.clear();

    for (int i = 0; i < nLuaState; ++i)
    {
        std::shared_ptr<LuaRuntime> runtime = CreateLuaRuntime();
        if (!runtime)
        {
            m_vecLuaState.clear();
            return false;
        }

        m_vecLuaState.emplace_back(std::move(runtime));
    }

    return true;
}

std::shared_ptr<LuaRuntime> LuaManager::CreateLuaRuntime()
{
    std::shared_ptr<LuaRuntime> runtime = std::make_shared<LuaRuntime>();
    if (runtime->Init() != RET_SUCCESS)
    {
        Log(LOGTYPE, "LuaRuntime::Init failed");
        return nullptr;
    }

    // 添加包路径
    for (const std::string& path : m_vPacketPaths)
        runtime->AddPackagePath(path);

    // 先注册内建函数，再执行脚本；否则脚本加载时调用 debug_print 会报 nil
    runtime->RegisterFunction("debug_print", &LuaManager::HandleLuaPrintDebug, this);

    for (const std::string& file : m_vecLuaFile)
    {
        // 加载lua文件
        if (runtime->LoadFile(file) != RET_SUCCESS)
            Log(LOGTYPE, runtime->GetLastError().ToString());
    }

    return runtime;
}

std::shared_ptr<LuaRuntime> LuaManager::GetFreeLuaRuntime()
{
    std::lock_guard<std::mutex> lk(m_mutexLuaState);

    for (auto& runtime : m_vecLuaState)
    {
        // 只有容器自己持有（use_count == 1）才表示空闲
        if (runtime.use_count() == 1)
            return runtime;
    }

    return nullptr;
}

/*************** 执行 ***************/

int LuaManager::ExecuteLuaFile(const std::string& filename)
{
    std::shared_ptr<LuaRuntime> runtime = GetFreeLuaRuntime();
    if (!runtime)
    {
        Log(LOGTYPE, "ExecuteLuaFile failed: no free lua runtime");
        return RET_FAILED;
    }

    int ret = runtime->ExecuteFile(filename);
    return ret;
}

int LuaManager::ExecuteScript(const std::string& script)
{
    std::shared_ptr<LuaRuntime> runtime = GetFreeLuaRuntime();
    if (!runtime)
    {
        Log(LOGTYPE, "ExecuteScript failed: no free lua runtime");
        return RET_FAILED;
    }

    int ret = runtime->ExecuteScript(script);
    return ret;
}

/*************** Lua 回调 ***************/

void LuaManager::HandleLuaPrintDebug(sol::variadic_args args)
{
    // 默认选项：16 KB 输出上限、只展开最外层 table。
    // 需要展开嵌套 table 时传 options.max_depth = -1 即可。
    const std::string message = LuaFormatter::Format(args, args.lua_state());

    Log(1, message);
}
