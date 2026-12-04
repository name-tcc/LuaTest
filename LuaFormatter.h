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
};

#endif // LUA_FORMATTER_H_
