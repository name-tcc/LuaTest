#ifndef LUA_DEFS_H_
#define LUA_DEFS_H_

#include <string>

enum class LuaErrorType
{
    NONE = 0,

    INIT_ERROR,         // Lua 初始化错误
    LOAD_ERROR,         // 文件加载或编译错误
    EXECUTE_ERROR,      // 脚本执行错误
    FUNCTION_ERROR,     // Lua 函数调用错误
    ARGUMENT_ERROR,     // 参数或返回值转换错误
    CPP_EXCEPTION,      // C++ 异常
};

// lua 错误
struct LuaError
{
    // 错误类型
    LuaErrorType type = LuaErrorType::NONE;

    std::string  source; // 文件名/函数名 或者脚本来源
    std::string  msg;    // 错误信息

    void Clear()
    {
        type = LuaErrorType::NONE;
        source.clear();
        msg.clear();
    }

    // 是否存在错误
    bool HasError() const
    {
        return type != LuaErrorType::NONE;
    }
};

#endif // LUA_DEFS_H_
