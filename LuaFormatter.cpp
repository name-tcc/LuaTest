#include "LuaFormatter.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstddef>
#include <string>
#include <string_view>
#include <system_error>
#include <unordered_set>
#include <utility>
#include <vector>

namespace
{
    // 单次格式化的上下文：持有输出缓冲、深度、长度等状态
    class FormatterContext
    {
    public:
        FormatterContext(
            lua_State* state,
            const LuaFormatOptions& options)
            : m_state(state),
            m_maxOutput(std::max<std::size_t>(options.max_output, 32)),
            m_maxDepth(options.max_depth)
        {
            m_output.reserve(std::min<std::size_t>(m_maxOutput, 1024));
        }

        std::string FormatArgs(sol::variadic_args args)
        {
            bool first = true;

            // variadic_args 直接引用 Lua 栈上的参数，
            // 参数个数包含 nil，不需要额外的 n 字段。
            for (std::size_t i = 0; i < args.size(); ++i)
            {
                if (IsTruncated())
                    break;

                if (!first)
                    Append(" ");

                sol::object value = args.get<sol::object>(
                    static_cast<std::ptrdiff_t>(i));

                FormatValue(value, 0, false);

                first = false;
            }

            return std::move(m_output);
        }

    private:
        static constexpr std::size_t MAX_TABLE_ELEMENTS = 256;

        static constexpr std::string_view TRUNCATED_TEXT =
            "...<truncated>";

    private:
        lua_State* m_state = nullptr;

        std::string m_output;

        std::size_t m_maxOutput = 0;

        int m_maxDepth = 1;

        std::size_t m_elementCount = 0;

        bool m_truncated = false;

        // 只记录当前递归路径上的 table，避免循环引用
        std::unordered_set<const void*> m_activeTables;

    private:
        bool IsTruncated() const
        {
            return m_truncated;
        }

        // 统一追加字符串，控制最大输出长度
        void Append(std::string_view text)
        {
            if (m_truncated || text.empty())
                return;

            const std::size_t suffix_size = TRUNCATED_TEXT.size();

            // 为截断标记预留空间
            const std::size_t content_limit =
                m_maxOutput - suffix_size;

            if (m_output.size() + text.size() <= content_limit)
            {
                m_output.append(text.data(), text.size());
                return;
            }

            const std::size_t remaining =
                content_limit > m_output.size()
                ? content_limit - m_output.size()
                : 0;

            if (remaining > 0)
            {
                m_output.append(text.data(), remaining);
            }

            m_output.append(TRUNCATED_TEXT.data(),
                TRUNCATED_TEXT.size());

            m_truncated = true;
        }

        void AppendChar(char ch)
        {
            Append(std::string_view(&ch, 1));
        }

        // 整数转换
        void AppendInteger(lua_Integer value)
        {
            char buffer[64];

            const auto result = std::to_chars(
                buffer,
                buffer + sizeof(buffer),
                value);

            if (result.ec == std::errc{})
            {
                Append(std::string_view(
                    buffer,
                    static_cast<std::size_t>(result.ptr - buffer)));
            }
            else
            {
                Append("<number-error>");
            }
        }

        // 浮点转换：使用最短往返表示，避免 0.1 变成 0.10000000000000001
        void AppendNumber(double value)
        {
            if (std::isnan(value))
            {
                Append("nan");
                return;
            }

            if (std::isinf(value))
            {
                Append(value > 0 ? "inf" : "-inf");
                return;
            }

            char buffer[64];

            const auto result = std::to_chars(
                buffer,
                buffer + sizeof(buffer),
                value);

            if (result.ec == std::errc{})
            {
                Append(std::string_view(
                    buffer,
                    static_cast<std::size_t>(result.ptr - buffer)));
            }
            else
            {
                Append("<number-error>");
            }
        }

        // 根据 Lua 数字的实际类型选择整数或浮点输出
        void AppendNumberValue(const sol::object& obj)
        {
            obj.push();

            const bool is_integer = lua_isinteger(m_state, -1) != 0;

            lua_pop(m_state, 1);

            if (is_integer)
                AppendInteger(obj.as<lua_Integer>());
            else
                AppendNumber(obj.as<double>());
        }

        // 输出带引号的字符串，并转义特殊字符
        void AppendQuotedString(std::string_view value)
        {
            AppendChar('"');

            for (unsigned char ch : value)
            {
                if (IsTruncated())
                    break;

                switch (ch)
                {
                case '"':
                    Append("\\\"");
                    break;

                case '\\':
                    Append("\\\\");
                    break;

                case '\n':
                    Append("\\n");
                    break;

                case '\r':
                    Append("\\r");
                    break;

                case '\t':
                    Append("\\t");
                    break;

                case '\0':
                    Append("\\0");
                    break;

                default:
                    if (ch < 0x20 || ch == 0x7f)
                    {
                        static constexpr char HEX[] = "0123456789ABCDEF";

                        char escaped[] = {
                            '\\', 'x',
                            HEX[(ch >> 4) & 0x0F],
                            HEX[ch & 0x0F]
                        };

                        Append(std::string_view(escaped, sizeof(escaped)));
                    }
                    else
                    {
                        AppendChar(static_cast<char>(ch));
                    }
                    break;
                }
            }

            AppendChar('"');
        }

        // 判断字符串能否作为 Lua 标识符输出
        static bool IsValidIdentifier(std::string_view value)
        {
            if (value.empty())
                return false;

            const auto is_alpha = [](char ch)
            {
                return (ch >= 'a' && ch <= 'z')
                    || (ch >= 'A' && ch <= 'Z')
                    || ch == '_';
            };

            if (!is_alpha(value.front()))
                return false;

            for (char ch : value)
            {
                if (!is_alpha(ch) && !(ch >= '0' && ch <= '9'))
                    return false;
            }

            return true;
        }

        // 稳定排序用的 key 类型顺序
        static int KeyTypeRank(sol::type type)
        {
            switch (type)
            {
            case sol::type::number:
                return 0;

            case sol::type::string:
                return 1;

            case sol::type::boolean:
                return 2;

            default:
                return 3;
            }
        }

        // 只负责排序，不负责输出
        static bool LessKey(const sol::object& lhs, const sol::object& rhs)
        {
            const int lhs_rank = KeyTypeRank(lhs.get_type());
            const int rhs_rank = KeyTypeRank(rhs.get_type());

            if (lhs_rank != rhs_rank)
                return lhs_rank < rhs_rank;

            switch (lhs.get_type())
            {
            case sol::type::number:
                if (lhs.is<lua_Integer>() && rhs.is<lua_Integer>())
                    return lhs.as<lua_Integer>() < rhs.as<lua_Integer>();

                return lhs.as<double>() < rhs.as<double>();

            case sol::type::string:
                return lhs.as<std::string>() < rhs.as<std::string>();

            case sol::type::boolean:
                return !lhs.as<bool>() && rhs.as<bool>();

            default:
                return false;
            }
        }

        // 格式化 table 中非数组部分的 key
        void FormatTableKey(const sol::object& key)
        {
            switch (key.get_type())
            {
            case sol::type::string:
            {
                const std::string value = key.as<std::string>();

                if (IsValidIdentifier(value))
                {
                    Append(value);
                }
                else
                {
                    AppendChar('[');
                    AppendQuotedString(value);
                    AppendChar(']');
                }

                break;
            }

            case sol::type::number:
                AppendChar('[');
                AppendNumberValue(key);
                AppendChar(']');
                break;

            case sol::type::boolean:
                Append(key.as<bool>() ? "[true]" : "[false]");
                break;

            default:
                Append("[<key>]");
                break;
            }
        }

        // 尝试调用 __tostring；失败时返回 false，由调用方回退到普通格式化
        bool TryFormatTostring(const sol::object& obj)
        {
            const sol::type type = obj.get_type();

            if (type != sol::type::table && type != sol::type::userdata)
                return false;

            // 防止 __tostring 内部再次 debug_print 导致递归
            static thread_local int s_tostringDepth = 0;

            if (s_tostringDepth > 0)
                return false;

            ++s_tostringDepth;

            struct DepthGuard
            {
                int& depth;
                ~DepthGuard() { --depth; }
            } guard{ s_tostringDepth };

            const int base = lua_gettop(m_state);

            obj.push();

            if (luaL_getmetafield(m_state, -1, "__tostring") == LUA_TNIL)
            {
                lua_settop(m_state, base);
                return false;
            }

            lua_pushvalue(m_state, -2);

            if (lua_pcall(m_state, 1, 1, 0) != LUA_OK)
            {
                lua_settop(m_state, base);
                return false;
            }

            std::size_t length = 0;
            const char* text = lua_tolstring(m_state, -1, &length);

            if (text == nullptr)
            {
                lua_settop(m_state, base);
                return false;
            }

            Append(std::string_view(text, length));
            lua_settop(m_state, base);
            return true;
        }

        // 格式化 Lua 中的任意值
        void FormatValue(
            const sol::object& obj,
            int depth,
            bool quote_string)
        {
            if (IsTruncated())
                return;

            switch (obj.get_type())
            {
            case sol::type::nil:
                Append("nil");
                break;

            case sol::type::string:
            {
                const std::string value = obj.as<std::string>();

                if (quote_string)
                    AppendQuotedString(value);
                else
                    Append(value);

                break;
            }

            case sol::type::number:
                AppendNumberValue(obj);
                break;

            case sol::type::boolean:
                Append(obj.as<bool>() ? "true" : "false");
                break;

            case sol::type::table:
                if (TryFormatTostring(obj))
                    break;

                FormatTable(obj.as<sol::table>(), depth + 1);
                break;

            case sol::type::userdata:
                if (TryFormatTostring(obj))
                    break;

                Append("<userdata>");
                break;

            case sol::type::function:
                Append("<function>");
                break;

            case sol::type::thread:
                Append("<thread>");
                break;

            case sol::type::lightuserdata:
                Append("<lightuserdata>");
                break;

            default:
                Append("<unknown>");
                break;
            }
        }

        // 获取 table 的身份，用于循环引用检测
        const void* GetTableIdentity(const sol::table& table)
        {
            table.push();

            const void* identity = lua_topointer(m_state, -1);

            lua_pop(m_state, 1);

            return identity;
        }

        // 获取 table 的数组部分长度，不触发 __len
        std::size_t GetArraySize(const sol::table& table)
        {
            table.push();

            const std::size_t size = static_cast<std::size_t>(
                lua_rawlen(m_state, -1));

            lua_pop(m_state, 1);

            return size;
        }

        // 递归格式化 table
        void FormatTable(
            const sol::table& table,
            int depth)
        {
            if (IsTruncated())
                return;

            // max_depth < 0 表示不限制层数
            if (m_maxDepth >= 0 && depth > m_maxDepth)
            {
                Append("{...}");
                return;
            }

            const void* identity = GetTableIdentity(table);

            if (identity == nullptr)
            {
                Append("{<invalid-table>}");
                return;
            }

            // 检查当前递归路径中是否已经出现过该 table
            if (!m_activeTables.insert(identity).second)
            {
                Append("<cycle>");
                return;
            }

            const std::size_t array_size = GetArraySize(table);

            // 先收集哈希部分，排序后再输出，保证日志稳定
            std::vector<std::pair<sol::object, sol::object>> entries;

            for (const auto& item : table)
            {
                if (item.first.is<lua_Integer>())
                {
                    const lua_Integer key = item.first.as<lua_Integer>();

                    if (key >= 1
                        && key <= static_cast<lua_Integer>(array_size))
                    {
                        continue;
                    }
                }

                entries.emplace_back(item.first, item.second);
            }

            std::stable_sort(
                entries.begin(),
                entries.end(),
                [](const auto& lhs, const auto& rhs)
                {
                    return LessKey(lhs.first, rhs.first);
                });

            Append("{");

            bool first = true;
            bool limit_reached = false;

            // 数组部分：按 1..n 顺序输出，不显示 [1] =
            for (std::size_t i = 1; i <= array_size; ++i)
            {
                if (IsTruncated())
                    break;

                if (m_elementCount >= MAX_TABLE_ELEMENTS)
                {
                    if (!first)
                        Append(", ");

                    Append("...");
                    limit_reached = true;
                    break;
                }

                ++m_elementCount;

                if (!first)
                    Append(", ");

                sol::object value = table.raw_get<sol::object>(
                    static_cast<lua_Integer>(i));

                FormatValue(value, depth, true);

                first = false;
            }

            // 哈希部分：稳定排序后输出
            for (const auto& entry : entries)
            {
                if (IsTruncated() || limit_reached)
                    break;

                if (m_elementCount >= MAX_TABLE_ELEMENTS)
                {
                    if (!first)
                        Append(", ");

                    Append("...");
                    break;
                }

                ++m_elementCount;

                if (!first)
                    Append(", ");

                FormatTableKey(entry.first);

                Append(" = ");

                FormatValue(entry.second, depth, true);

                first = false;
            }

            Append("}");

            // 离开当前递归路径
            m_activeTables.erase(identity);
        }
    };
} // namespace

std::string LuaFormatter::Format(sol::variadic_args args,lua_State* state,
                                 const LuaFormatOptions& options)
{
    if (state == nullptr)
        return "<invalid-lua-state>";

    FormatterContext context(state, options);

    return context.FormatArgs(args);
}

std::string LuaFormatter::Format(const sol::protected_function_result& result,
                                 const LuaFormatOptions& options)
{
    lua_State* state = result.lua_state();

    if (state == nullptr)
        return "<invalid-lua-state>";

    // 执行失败或没有返回值：没有可格式化的内容
    if (!result.valid() || result.return_count() <= 0)
        return {};

    // sol 的返回值索引是绝对索引，直接桥接到现有的格式化逻辑
    sol::variadic_args args(state, result.stack_index(),
                            result.stack_index() + result.return_count() - 1);

    return Format(args, state, options);
}
