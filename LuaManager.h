#ifndef LUAMANAGER_H_
#define LUAMANAGER_H_

#include <atomic>
#include <cstddef>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "singleton.hpp"
#include "sol/sol.hpp"
#include "LuaRuntime.h"
#include "fmt/format.h"

// lua manager 实例
#define LUA_MANAGER (LuaManager::GetInstance())

// 日志回调：第二个参数是已经格式化好的消息，不是 printf 格式串
using LogCB = void (*)(int, const std::string&);

class LuaManager : public singleton<LuaManager>
{
    friend class singleton<LuaManager>;

public:
    // LuaManager初始化：扫描 ./Lua 并一次性创建 nLuaState 个 runtime
    int Init();

    // 使用现有文件列表重建所有 runtime（保留包路径 / 文件列表）
    int Reset();

    // 重新扫描 ./Lua 并重建所有 runtime
    int Reload();

    // 允许替换回调；传 nullptr 表示取消（日志回落到 stdout）
    void SetLogCallback(LogCB cb)
    {
        m_cbLog.store(cb, std::memory_order_release);
    }

    /*************** 绑定接口 ***************/
    template <typename Func, typename... Args>
    void RegisterFunction(const std::string& name, Func&& func, Args&&... args)
    {
        std::size_t count = 0;
        {
            std::lock_guard<std::mutex> lk(m_mutexLuaState);
            for (auto& runtime : m_vecLuaState)
            {
                runtime->RegisterFunction(name, func, args...);
                ++count;
            }
        }

        if (count == 0)
            Log(1, "RegisterFunction skipped (Init not called): " + name);
    }

    template <typename T, typename... Args>
    void RegisterType(const std::string& name, Args&&... args)
    {
        std::size_t count = 0;
        {
            std::lock_guard<std::mutex> lk(m_mutexLuaState);
            for (auto& runtime : m_vecLuaState)
            {
                runtime->RegisterType<T>(name, args...);
                ++count;
            }
        }

        if (count == 0)
            Log(1, "RegisterType skipped (Init not called): " + name);
    }

    /*************** 执行接口 ***************/
    // 执行已加载过的 lua 文件
    int ExecuteLuaFile(const std::string& filename);

    // 执行脚本字符串
    int ExecuteScript(const std::string& script);

    // 调用 lua 全局函数
    template <typename... Args>
    int ExecutFunction(const std::string& func_name, Args&&... args)
    {
        std::shared_ptr<LuaRuntime> runtime = GetFreeLuaRuntime();
        if (!runtime)
        {
            Log(1, "ExecutFunction failed: no free lua runtime");
            return RET_FAILED;
        }

        // 执行函数
        int ret = runtime->ExecutFunction(func_name, std::forward<Args>(args)...);
        if (RET_SUCCESS != ret)
        {
            const LuaError& lua_error = runtime->GetLastError();
            Log(LOGTYPE, fmt::format("Lua error：{}", lua_error.ToString()));
        }
        return ret;
    }

    // 调用 lua 全局函数，把结果（格式化后的返回值或错误）写入 result
    template <typename... Args>
    int ExecutFunction(const std::string& func_name, LuaResult& result, Args&&... args)
    {
        result.Clear();

        std::shared_ptr<LuaRuntime> runtime = GetFreeLuaRuntime();
        if (!runtime)
        {
            result.status = RET_FAILED;
            result.error.Set(LuaErrorType::INIT_ERROR, func_name, "no free lua runtime");
            result.text = result.error.DisplayText();

            Log(1, "ExecutFunction failed: no free lua runtime");
            return RET_FAILED;
        }

        // 执行函数（结果由 runtime 填充）
        int ret = runtime->ExecutFunction(func_name, result, std::forward<Args>(args)...);
        if (RET_SUCCESS != ret)
        {
            Log(LOGTYPE, fmt::format("Lua error：{}", result.error.ToString()));
        }
        return ret;
    }

    // 打断lua文件运行（预留）
    int InterruptLuaExecute(const std::string& filename);

    ~LuaManager();

    void WriteBroadcastLog(int logType, const char* fmt, ...);

protected:
    // 创建一个 runtime，并完成绑定 + 脚本加载
    std::shared_ptr<LuaRuntime> CreateLuaRuntime();

    // 从池中取一个空闲 runtime；池满返回 nullptr，不再隐式扩容
    std::shared_ptr<LuaRuntime> GetFreeLuaRuntime();

    // 查询lua handler 通过 state（预留）
    int QueryLuaHandlerByState(std::shared_ptr<LuaRuntime>& luastate, sol::this_state state);

    /************** Lua回调函数 **********/
    // 处理lua打印调试
    void HandleLuaPrintDebug(sol::variadic_args args);

private:
    LuaManager();

    // 调用方必须持有 m_mutexLuaState
    bool CreateRuntimePoolLocked();

    void Log(int level, const std::string& message);

private:
    std::unordered_map<sol::state*, std::shared_ptr<LuaRuntime>> m_state_handlers;  // sol state -> runtime 映射
    std::vector<std::shared_ptr<LuaRuntime>>                     m_vecLuaState;      // runtime 池
    std::vector<std::string>                                     m_vPacketPaths;     // 包路径
    std::vector<std::string>                                     m_vecLuaFile;       // 所有lua文件
    std::mutex                                                   m_mutexLuaState;    // runtime 池锁
    std::atomic<LogCB>                                           m_cbLog{nullptr};   // 日志回调
};

#endif // !LUAMANAGER_H_
