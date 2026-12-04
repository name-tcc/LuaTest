#include <filesystem>

#include "LuaManager.hxx"
#include "LuaDefs.h"
#include "LuaFormatter.h"
#include "fmt/format.h"

const int nLuaState = 1;
 

// 暂时设置Lua目录
const std::string LUADIR = "./Lua";
const int LOGTYPE = 999;

static int GetDirFileNames(const std::string &dir, std::vector<std::string> &subdirs, std::vector<std::string> &filenames)
{
    namespace fs = std::filesystem;
    fs::path path(dir);
    if (!fs::exists(path))
    {
        return -1;
    }

    fs::directory_iterator end_iter;
    for (fs::directory_iterator iter(path); iter != end_iter; ++iter)
    {
        if (fs::is_regular_file(iter->status()))
        {
            filenames.push_back(iter->path().generic_string()); // 通用字符串转换
        }

        if (fs::is_directory(iter->status()))
        {
            subdirs.push_back(iter->path().generic_string());
            GetDirFileNames(iter->path().generic_string(), subdirs, filenames);
        }
    }
    return filenames.size();
}

LuaManager::LuaManager()
{
    // 10个线程
    //m_thdpool = std::make_shared<NS2009::std_threadpool>(10);
}

LuaManager::~LuaManager()
{

   
}

void LuaManager::WriteBroadcastLog(int logType, const char* fmt, ...)
{
    va_list args;
    char buff[256]{ 0 };

    va_start(args, fmt);
    vsnprintf(buff, sizeof(buff) - 1, fmt, args);
    va_end(args);

    buff[sizeof(buff) - 1] = 0;

    if (m_cbLog)
    {
        m_cbLog(logType, buff);
    }
    else
    {
        std::cout << buff << std::endl;
    }
}

int LuaManager::Init()
{

    // 获取lua目录下面的所有lua文件
    if (GetDirFileNames(LUADIR, m_vPacketPaths, m_vecLuaFile) < 0)
    {
       //// SCOPEX_DRIVER_ERROR("GetDirFileNames failed {}", LUADIR);
        return RET_FAILED;
    }

    // 预加载lua 状态机
    for (int i = 0; i < nLuaState; ++i)
    {
        m_vecLuaState.emplace_back(CreateLuaRuntime());
    }

    return RET_SUCCESS;
}

int LuaManager::ResetState()
{

    return RET_SUCCESS;
}

int LuaManager::ExecuteLuaFile(const std::string& filename)
{
    auto runtime = GetFreeLuaRuntime();
    if (runtime == nullptr)
    {
        m_cbLog(1, "Not found state");
        return RET_FAILED;
    }


    return runtime->ExecuteFile(filename);
}

int LuaManager::ExecuteScript(const std::string& script)
{
    auto runtime = GetFreeLuaRuntime();
    if (runtime == nullptr)
    {
        m_cbLog(1, "Not found state");
        return RET_FAILED;
    }

    return runtime->ExecuteScript(script);
}


int LuaManager::InterruptLuaExecute(const std::string & filename)
{
    return RET_SUCCESS;
}

int LuaManager::ReloadLuaFile()
{
    m_vecLuaFile.swap(std::vector<std::string>());
    m_vecLuaState.swap(std::vector<std::shared_ptr<LuaRuntime>>());

    std::vector<std::string>().swap(m_vecLuaFile);

    // 获取lua目录下面的所有lua文件
    if (GetDirFileNames(LUADIR, m_vPacketPaths, m_vecLuaFile) < 0)
    {
       //// SCOPEX_DRIVER_ERROR("GetDirFileNames failed:{}", LUAFILEDIR.c_str());
        return RET_FAILED;
    }

    // 预加载lua 状态机
    for (int i = 0; i < nLuaState; ++i)
    {
        m_vecLuaState.emplace_back(CreateLuaRuntime());
    }

    return RET_SUCCESS;
}

std::shared_ptr<LuaRuntime> LuaManager::CreateLuaRuntime()
{
    std::shared_ptr<LuaRuntime> luastate(new LuaRuntime());
    luastate->Init();

    // 添加包路径
    for (auto &it : m_vPacketPaths)
        luastate->AddPackagePath(it);
    
    for (auto& it : m_vecLuaFile)
    {
        // 加载lua文件
        if (RET_SUCCESS != luastate->LoadFile(it))
        {
            const LuaError& error = luastate->GetLastError();

            m_cbLog(LOGTYPE, fmt::format("error source:{} msg:{}", error.source, error.msg).c_str());
        }
    }

    luastate->RegisterFunction("_debug_prinf", &LuaManager::HandleLuaPrintDebug, this);


    return luastate;
}

std::shared_ptr<LuaRuntime> LuaManager::GetFreeLuaRuntime()
{
    std::unique_lock<std::mutex> lock(m_mutexLuaState);
    // TODO: 在此处插入 return 语句
    auto iterstate = std::find_if(m_vecLuaState.begin(), m_vecLuaState.end(), [this](std::shared_ptr<LuaRuntime> &state) {

        return state.use_count() == 1;
    });


    if(iterstate == m_vecLuaState.end())
    {
        std::shared_ptr<LuaRuntime> state = CreateLuaRuntime();
        m_vecLuaState.emplace_back(state);
        return state;
    }

    return (*iterstate);
}

//int LuaManager::QueryLuaHandlerByState(std::shared_ptr<LuaStateHandler> &luastate, sol::this_state state)
//{
//    std::unique_lock<std::mutex> lock(m_mutexLuaState);
//
//    // TODO: 在此处插入 return 语句
//    auto iterstate = std::find_if(m_vecLuaState.begin(), m_vecLuaState.end(), [&state](std::shared_ptr<LuaStateHandler> &luastate) {
//
//        return luastate->GetSolState()->lua_state() == state;
//    });
//
//    if(iterstate == m_vecLuaState.end())
//    {
//        return RET_FAILED;
//    }
//    luastate = *iterstate;
//    return RET_SUCCESS;
//}


void LuaManager::HandleLuaPrintDebug(sol::variadic_args args)
{
    // 默认选项：16 KB 输出上限、只展开最外层 table。
    // 需要展开嵌套 table 时传 options.max_depth = -1 即可。
    std::string message = LuaFormatter::Format(args, args.lua_state());

    // log debug
    m_cbLog(1, message.c_str());
    
}
