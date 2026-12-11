#ifndef LUA_RUNTIME_H_
#define LUA_RUNTIME_H_

#include <map>
#include <string>

#include "sol/sol.hpp"
#include "LuaDefs.h"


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

    // 调用 Lua 全局函数，把结果（格式化后的返回值或错误）写入 result：
    //   成功：result.text 为格式化后的返回值（没有返回值时为空串），
    //         result.return_count 为返回值个数
    //   失败：result.text 为 "error: ..."，result.error 为结构化错误
    // 返回 RET_SUCCESS / RET_FAILED
    template<typename... Args>
    int ExecutFunction(const std::string& func_name, LuaResult& result, Args&&... args)
    {
        ClearError();
        result.Clear();

        sol::object obj = m_lua[func_name];

        // 不是对应的函数
        //if (!obj.is<sol::protected_function>())
        //{
        //    return FillErrorResult(result, LuaErrorType::FUNCTION_ERROR, func_name,
        //                           "Lua function not found: " + func_name);
        //}

        // 得到函数
        sol::protected_function func = obj.as<sol::protected_function>();

        // 执行函数
        sol::protected_function_result call = func(std::forward<Args>(args)...);

        if (!call.valid())
        {
            sol::error err = call;
            sol::call_status status = call.status();

            return FillErrorResult(result, LuaErrorType::EXECUTE_ERROR, func_name, status, err.what());
        }

        return FillSuccessResult(result, call);
    }

    // 调用 Lua 全局函数（不关心返回值）
    template<typename... Args>
    int ExecutFunction(const std::string& func_name, Args&&... args) 
    {
        ClearError();

        sol::object obj = m_lua[func_name];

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

            return SetSolError(LuaErrorType::EXECUTE_ERROR, "script", status, err.what());
        }

        return RET_SUCCESS;
    }

    // 调用 Lua 全局函数并取出所有返回值
    template<typename... Args>
    int ExecutFunction(sol::variadic_results& results, const std::string& func_name, Args&&... args)
    {
        ClearError();

        sol::object obj = m_lua[func_name];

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

            return SetSolError(LuaErrorType::EXECUTE_ERROR, "script", status, err.what());
        }

        results.clear();
        for (int i = 0; i < result.return_count(); ++i)
        {
            results.push_back(result[i].as<sol::object>());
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

    // 复位状态机
    void ResetState();

    const LuaError& GetLastError() const
    {
        return m_last_error;
    }

private:
    // 得到lua函数名    
    std::string GetLuaFunctionName(const std::string& file_name);

    void ClearError()
    {
        m_last_error.Clear();
    }

    int SetError(LuaErrorType type, const std::string& source, const std::string& message);

    // 记录一条带 sol 状态的错误（统一拼接 error 文本，避免逗号表达式 bug）
    int SetSolError(LuaErrorType type, const std::string& source, sol::call_status status,
                    const std::string& message);

    // 把错误写入 result（同时更新 m_last_error）
    int FillErrorResult(LuaResult& result, LuaErrorType type, const std::string& source,
                        const std::string& message);

    int FillErrorResult(LuaResult& result, LuaErrorType type, const std::string& source,
                        sol::call_status status, const std::string& message);

    // 把成功的调用结果（格式化后的返回值）写入 result
    int FillSuccessResult(LuaResult& result, const sol::protected_function_result& call);

private:
    sol::state   m_lua;                            // lua状态机sol实例              
    std::string  m_lua_file;                       // lua文件
    LuaError     m_last_error;                     // 上次错误


};
#endif // !LUAMANAGER_H_
