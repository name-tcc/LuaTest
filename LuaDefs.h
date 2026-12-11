#ifndef LUA_DEFS_H_
#define LUA_DEFS_H_

// 必须在任何引入 sol/sol.hpp 的头文件之前定义，保证所有编译单元 ABI/安全检查一致
#ifndef SOL_ALL_SAFETIES_ON
#define SOL_ALL_SAFETIES_ON 1
#endif

#include <sstream>
#include <string>
#include <thread>
#include <utility>

enum RetValue
{
    RET_SUCCESS = 0,
    RET_FAILED  = -1,
};

// 日志类型：沿用原来的约定，999 表示 Lua 错误
const int LOGTYPE = 999;

enum class LuaErrorType
{
    NONE = 0,

    INIT_ERROR,     // Lua 初始化 / 调度错误
    LOAD_ERROR,     // 文件加载或编译错误
    EXECUTE_ERROR,  // 脚本执行错误
    FUNCTION_ERROR, // Lua 函数查找或调用错误
    ARGUMENT_ERROR, // 参数或返回值转换错误
    CPP_EXCEPTION,  // C++ 异常
};

inline const char* LuaErrorTypeToString(LuaErrorType type)
{
    switch (type)
    {
    case LuaErrorType::NONE:           return "NONE";
    case LuaErrorType::INIT_ERROR:     return "INIT_ERROR";
    case LuaErrorType::LOAD_ERROR:     return "LOAD_ERROR";
    case LuaErrorType::EXECUTE_ERROR:  return "EXECUTE_ERROR";
    case LuaErrorType::FUNCTION_ERROR: return "FUNCTION_ERROR";
    case LuaErrorType::ARGUMENT_ERROR: return "ARGUMENT_ERROR";
    case LuaErrorType::CPP_EXCEPTION:  return "CPP_EXCEPTION";
    default:                           return "UNKNOWN";
    }
}

// Lua 错误信息
struct LuaError
{
    LuaErrorType    type = LuaErrorType::NONE;
    // 产生错误的线程 id：用 thread::id 保存，避免每次出错都做一次字符串格式化，
    // 只有真正需要输出（ToString）时才转换。
    std::thread::id thread_id{};
    std::string     source; // 文件名 / 函数名 / 脚本来源
    std::string     msg;    // 错误详细信息

    LuaError() = default;

    LuaError(LuaErrorType error_type, std::string error_source, std::string message,
             std::thread::id tid = std::this_thread::get_id())
        : type(error_type),
          thread_id(tid),
          source(std::move(error_source)),
          msg(std::move(message))
    {
    }

    void Set(LuaErrorType error_type, std::string error_source, std::string message,
             std::thread::id tid = std::this_thread::get_id())
    {
        type      = error_type;
        thread_id = tid;
        source    = std::move(error_source);
        msg       = std::move(message);
    }

    void Clear()
    {
        type = LuaErrorType::NONE;
        thread_id = std::thread::id{};
        source.clear();
        msg.clear();
    }

    bool HasError() const
    {
        return type != LuaErrorType::NONE;
    }

    // 线程 id 的字符串形式，只在需要输出时转换
    std::string ThreadIdString() const
    {
        if (thread_id == std::thread::id{})
            return {};

        std::ostringstream oss;
        oss << thread_id;
        return oss.str();
    }

    // 给用户看的一行描述：error: xxx（HTTP / REPL 用）
    std::string DisplayText() const
    {
        if (!HasError())
            return {};

        return "error: " + msg;
    }

    // 写日志用：类型 / 线程 / 来源 / 详细信息
    std::string ToString() const
    {
        if (!HasError())
            return {};

        std::string result;
        result += '[';
        result += LuaErrorTypeToString(type);
        result += "] tid=";
        result += ThreadIdString();
        result += " source=";
        result += source;
        result += " | msg=";
        result += msg;
        return result;
    }
};

// Lua 函数/脚本的调用结果：
//   成功：text 为格式化后的返回值（没有返回值时为空串）
//   失败：text 为 "error: ..."，error 里保留结构化错误信息
struct LuaResult
{
    int         status       = RET_FAILED; // RET_SUCCESS / RET_FAILED
    int         return_count = 0;          // Lua 返回值个数
    std::string text;                      // 成功：返回值；失败：错误描述
    LuaError    error;                     // 失败时的结构化错误

    bool Ok() const
    {
        return status == RET_SUCCESS;
    }

    void Clear()
    {
        status       = RET_FAILED;
        return_count = 0;
        text.clear();
        error.Clear();
    }
};

#endif // LUA_DEFS_H_
