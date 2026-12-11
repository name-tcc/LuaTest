#ifndef LUA_FORMATTER_H_
#define LUA_FORMATTER_H_

#include <cstddef>
#include <string>

#include "sol/sol.hpp"

// debug_print 的格式化选项
struct LuaFormatOptions
{
    // 最大输出长度（字节），超出后追加 "...<truncated>"
    std::size_t max_output = 16 * 1024;

    // table 展开层数：
    //   1  = 只展开最外层，嵌套 table 显示 {...}
    //   -1 = 不限制层数（仍受 max_output 保护）
    int max_depth = 1;
};

// Lua 值的调试格式化
class LuaFormatter
{
public:
    // 格式化 Lua 可变参数
    // args: Lua 函数收到的可变参数
    // state: 当前 Lua 虚拟机
    // options: 输出长度、展开层数等选项
    static std::string Format(sol::variadic_args args, lua_State* state,
                              const LuaFormatOptions& options = LuaFormatOptions{});

    // 格式化一次函数调用的返回值（调用方通过 ExecutFunction 拿到的结果）
    // 没有返回值或结果无效时返回空串；多个返回值之间用空格分隔。
    // 注意：result 必须仍然有效（返回值还在 Lua 栈上）时调用。
    static std::string Format(const sol::protected_function_result& result,
                              const LuaFormatOptions& options = LuaFormatOptions{});
};

#endif // LUA_FORMATTER_H_
