#ifndef LUAMANAGER_H_
#define LUAMANAGER_H_

#define SOL_ALL_SAFETIES_ON 1 // 强制启用安全检查和异常

#include <unordered_map>
#include <vector>
#include <memory>
#include <mutex>

#include "singleton.hpp"
#include "sol/sol.hpp"
#include "LuaRuntime.h"


// lua manager 实例
#define LUA_MANAGER (LuaManager::GetInstance())

using LogCB = void (*)(int, const char*, ...);

class LuaManager : public singleton<LuaManager>
{
    friend class singleton<LuaManager>;

public:
    // LuaManager初始化
    int Init();

    // Lua复位
    int ResetState();

    //  函数执行
    int ExecuteLuaFile(const std::string &filename);

    template<typename... Args>
    int ExecutFunction(const std::string& func_name, Args&&... args)
    {
        auto runtime = GetFreeLuaRuntime();
        if (runtime == nullptr)
        {
            m_cbLog(1, "Not found state");
            return RET_FAILED;
        }

        return runtime->ExecutFunction(func_name, std::forward<Args>(args)...);
    }

    // 执行脚本
    int ExecuteScript(const std::string& sript);


    // 打断lua文件运行
    int InterruptLuaExecute(const std::string &filename);

    // 重新加载lua文件
    int ReloadLuaFile();

    ~LuaManager();

    void WriteBroadcastLog(int logType, const char* fmt, ...);


protected:
    // 创建lua handler
    std::shared_ptr<LuaRuntime> CreateLuaRuntime();

    // 获取lua handler
    std::shared_ptr<LuaRuntime> GetFreeLuaRuntime();

    // 查询lua handler 通过 state
    int QueryLuaHandlerByState(std::shared_ptr<LuaRuntime> &luastate, sol::this_state state);

    /************** Lua回调函数 **********/
    // 定义和注册给Lua模块接口
    // 
    // 处理lua打印调试
    void HandleLuaPrintDebug(sol::variadic_args args);

private:
    LuaManager();
    
    std::unordered_map<sol::state *, std::shared_ptr<LuaRuntime>>                    m_state_handlers;      //多线程 rw lua指针-封装对象指针 映射   

    std::vector<std::shared_ptr<LuaRuntime>>                                         m_vecLuaState;         // state容器

    std::vector<std::string>                                                         m_vPacketPaths;        // 包路径
    std::vector<std::string>                                                         m_vecLuaFile;          // 所有lua文件
    std::mutex                                                                       m_mutexLuaState;       // lua状态机锁
    LogCB              m_cbLog;
                                                        

};

#endif // !LUAMANAGER_H_



