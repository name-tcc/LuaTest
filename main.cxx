/*** 
 * @Author: TanChangCheng
 * @Date: 2025-07-28 16:35:49
 * @LastEditTime: 2025-07-28 17:34:31
 * @LastEditors: TanChangCheng
 * @Description: DIY by yourself
 * @FilePath: \LuaTest\main.cpp
 * @
 */

#include "magic_enum/magic_enum_all.hpp"
#include "fmt/core.h"
#include <iostream>
#include <map>

#include "LuaRuntime.h"
#include "LuaManager.h"

struct TestMotor
{
    int id = 0;
    double speed = 0.0;
    std::string name;

    TestMotor() = default;

    TestMotor(int id_, double speed_)



        : id(id_), speed(speed_)
    {
    }
};

int main()
{

    LUA_MANAGER->Init();

    LuaResult lua_result;
    if(RET_SUCCESS != LUA_MANAGER->ExecutFunction("support_function", lua_result))
    {
        std::cout << lua_result.error.ToString() << std::endl;
    }

    std::cout << "Exec Successful\n";

    std::cout << lua_result.text << "\n";

    if (RET_SUCCESS != LUA_MANAGER->ExecutFunction("sss", lua_result))
    {
        std::cout << lua_result.error.ToString() << std::endl;
    }

    std::cout << "Exec Successful\n";

    std::cout << lua_result.text << "\n";


#if 0
    LuaRuntime runtime;
    runtime.Init();
    runtime.AddPackagePath("./Lua/test");

    // C++ 自定义类型：通过 __tostring 控制 debug_print 的输出
    runtime.()->new_usertype<TestMotor>(
        "TestMotor",
        sol::constructors<TestMotor(), TestMotor(int, double)>(),
        sol::meta_function::to_string,
        [](const TestMotor& motor)
        {
            return fmt::format(
                "TestMotor(id={}, speed={}, name={})",
                motor.id,
                motor.speed,
                motor.name);
        },
        "id", &TestMotor::id,
        "speed", &TestMotor::speed,
        "name", &TestMotor::name);

    runtime.LoadFile("./Lua/test/cpp_if.lua");
    runtime.LoadFile("./Lua/test/test_if.lua");

    runtime.ExecuteScript(R"( debug_p(1,2) )");
    
    runtime.ExecutFunction("test", 4, 5);
    if (RET_SUCCESS != runtime.ExecuteFile("test_file.lua"))
    {
        const LuaError& error = runtime.GetLastError();

        std::cout << "Lua Error" << std::endl;
        std::cout << "Source: " << error.source << std::endl;
        std::cout << "Message: " << error.msg << std::endl;
    }

    //runtime.RegisterFunction("_debug_print", &HandleLuaPrintDebug);


    runtime.RegisterFunction("_debug_print", &LuaRuntime::HandleLuaPrintDebug, &runtime);


    if (RET_SUCCESS != runtime.ExecuteScript(  R"( debug_print(2) )" ))
    {
        const LuaError& error = runtime.GetLastError();

        std::cout << "Lua Error" << std::endl;
        std::cout << "Source: " << error.source << std::endl;
        std::cout << "Message: " << error.msg << std::endl;
    }

    // 单层 table 打印测试：table 只展开一层，嵌套 table 显示为 {...}
    runtime.ExecuteScript(R"LUA(
        debug_print({10, 20, name = "test", nested = {1, 2}}, "1", 2, "test", 4)
        debug_print(nil, "a", nil, 3)
        debug_print(2.0, 2, 0.1, 3.14)
        debug_print({ z = 1, a = 2, [10] = "ten", [3] = "three", 4, 5 })

        local point = setmetatable({ x = 1, y = 2 }, {
            __tostring = function(self)
                return string.format("Point(%d, %d)", self.x, self.y)
            end
        })
        debug_print(point)
    )LUA");

    // C++ 自定义类型：走 __tostring 输出
    runtime.ExecuteScript(R"LUA(
        local motor = TestMotor.new(7, 1200.5)
        motor.name = "focus"
        debug_print(motor, {1, 2, name = "nested"}, 3.1400, 0.1250, 1.0, 1.10)
    )LUA");
#endif

    return  0;
}
