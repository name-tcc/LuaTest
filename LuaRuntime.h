#ifndef LUA_RUNTIME_H_
#define LUA_RUNTIME_H_

#include <thread>
#include <atomic>
#include <sstream>
#include <map>

#include "sol/sol.hpp"
#include "LuaDefs.h"

enum RetValue
{
    RET_SUCCESS,
    RET_FAILED,
};

class LuaRuntime 
{
public:
    // 状态机使用状态枚举
    enum class STATESTATUS
    {
        STATE_FREE = 0, // 空闲
        STATE_USED = 1, // 使用
    };

    LuaRuntime();
    ~LuaRuntime();

    /**初始化相关**/

    // 初始化
    int Init();

    // 添加依赖包路径
    int AddPackagePath(const std::string& str_path);

    // 加载lua文件 会缓存编译结果
    int LoadFile(const std::string& file);


    /**执行相关**/
    // 执行已经加载的lua文件
    int ExecuteFile(const std::string& file);

    // 调用 Lua 全局函数
    template<typename... Args>
    int ExecutFunction(const std::string& func_name, Args&&... args) 
    {
        ClearError();
        m_exec_thdid = std::this_thread::get_id();

        sol::object obj = m_lua[func_name];

        std::string err;

        // 是对应的函数
        if (!obj.is<sol::protected_function>())
        {
            return SetError(LuaErrorType::FUNCTION_ERROR, func_name, "Lua function not found");
        }

        // 得到函数
        sol::protected_function func = obj.as<sol::protected_function>();

        // 执行函数
        sol::protected_function_result result = func(std::forward<Args>(args)...);

        if (!result.valid())
        {
            sol::error err = result;
            sol::call_status status = result.status();

            return SetError(LuaErrorType::EXECUTE_ERROR, "script", ("status:{} err:{}", sol::to_string(status), err.what()));
        }


        return RET_SUCCESS;
    }

    // 注册 C++ 函数给 Lua 调用
    template<typename Func, typename... Args>
    void RegisterFunction(const std::string& lua_func_name, Func&& func, Args&&... args)
    {
        m_lua.set_function(lua_func_name, std::forward<Func>(func), std::forward<Args>(args)...);
    }

    // 注册 C++ 类型
    template<typename T, typename... Args>
    void RegisterType(const std::string& name,Args&&... args)
    {
        m_lua.new_usertype<T>(name, std::forward<Args>(args)...);
    }


    // 执行脚本
    int ExecuteScript(const std::string& sript);


    // 获取执行的Lua 文件名
    std::string GetExecFileName()
    {
        return m_lua_file;
    }

    // 线程id转换
    std::string GetThreadId()
    {
        std::stringstream ss;
        ss << m_exec_thdid.load();
        return ss.str();
    }

    // 复位状态机
    void ResetState();

    const LuaError& GetLastError() const
    {
        return m_last_error;
    }

protected:
    //生成对象的线程
    std::atomic<std::thread::id>    m_exec_thdid{ std::thread().get_id() };
    
private:
    // 得到lua函数名    
    std::string GetLuaFunctionName(const std::string& file_name);

    void ClearError()
    {
        m_last_error.Clear();
    }

    int SetError(LuaErrorType type, const std::string& source, const std::string& message);

private:
    sol::state   m_lua;                            // lua状态机sol实例              
    std::string  m_lua_file;                     // lua文件
    LuaError     m_last_error;                     // 上次错误


};
#endif // !LUAMANAGER_H_





