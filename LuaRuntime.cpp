#include "LuaRuntime.h"
#include "LuaFormatter.h"
#include "fmt/format.h"

// 设置lua处理异常函数
static int LuaExceptionHandler(lua_State * L, sol::optional<const std::exception&> maybe_exception, sol::string_view description)
{   
	// MLOG(LOG_ERROR, "An exception occurred in a function, here's what it says ");
     
    std::string err;
    
    //  是异常
    if (maybe_exception)
    {
        const std::exception& ex = *maybe_exception;
        err = maybe_exception->what();
       // SCOPEX_DRIVER_ERROR("Exception is {}", std::string(ex.what()));
    }
    else
    {
        // 打印一下反馈的描述信息
       // SCOPEX_DRIVER_ERROR("Description is {}", std::string(description.data()));

        err.assign(description.data(), description.size());
    }


    return sol::stack::push(L, description);
}

static int LuaPanicHandler(lua_State* L)
{
    const char* error_message = lua_tostring(L, -1);

    if (error_message != nullptr)
    {
        std::cerr << "[Lua Panic] " << error_message << std::endl;
    }
    else
    {
        std::cerr << "[Lua Panic] Unknown Lua panic error" << std::endl;
    }

    return 0;
}


LuaRuntime::LuaRuntime()
{
}

LuaRuntime::~LuaRuntime()
{
}

int LuaRuntime::Init()
{
    //m_lua.set_panic(sol::c_call<decltype(&my_panic), &my_panic>);

    m_lua.set_panic(&LuaPanicHandler);

    // 设置异常处理函数
    m_lua.set_exception_handler(LuaExceptionHandler);

    // 第一阶段先开放常用标准库
    m_lua.open_libraries(sol::lib::base, sol::lib::package, sol::lib::string, sol::lib::table,
                         sol::lib::math, sol::lib::io,      sol::lib::os);

    return RET_SUCCESS;
}

int LuaRuntime::AddPackagePath(const std::string& str_path)
{
#if 0
    std::string new_path = "package.path = package.path .. \"";
    if (str_path.empty())
    {
        return RET_FAILED;
    }

    if (str_path[0] != ';')
    {
        new_path += ";";
    }

    new_path += str_path;

    if (str_path[str_path.length() - 1] != '/')
    {
        new_path += "/";
    }

    new_path += "?.lua\" ";

    sol::protected_function_result pfr = m_lua.safe_script(new_path, &sol::script_pass_on_error);

    std::string error;
    if (!pfr.valid())
    {
        sol::error err = pfr;
        std::cout << ("scriptstr:{} error:{}", new_path, err.what());
        return RET_FAILED;
    }
#endif  

    if (str_path.empty())
        return RET_FAILED;

    sol::table package   = m_lua["package"];
    std::string old_path = package["path"];

    std::string new_path = old_path;

    if (!str_path.empty() && str_path.back() != '/')
    {
        new_path += ";" + str_path + "/?.lua";
    }
    else
    {
        new_path += ";" + str_path + "?.lua";
    }

    package["path"] = new_path;

    return RET_SUCCESS;
}

int LuaRuntime::LoadFile(const std::string& file)
{
    ClearError();

    sol::load_result chunk = m_lua.load_file(file);
    
    if (!chunk.valid())
    {
        sol::error err = chunk;

        sol::load_status status = chunk.status();

        return SetError(LuaErrorType::LOAD_ERROR, file, ("status:{} err:{}", sol::to_string(status), err.what()));
    }

    // 关键：执行这个 chunk，让文件里的 function debug_p 真正生效
    sol::protected_function_result result = chunk();
    if (!result.valid())
    {
        sol::error err = result;
        sol::call_status status = result.status();

        return SetError(LuaErrorType::EXECUTE_ERROR, file, ("status:{} err:{}", sol::to_string(status), err.what()));
    }

    return RET_SUCCESS;
}



int LuaRuntime::ExecuteFile(const std::string& file)
{
    ClearError();

    m_exec_thdid = std::this_thread::get_id();

    // 执行lua脚本
    auto proresult = m_lua.safe_script_file(file, &sol::script_pass_on_error);
    if (!proresult.valid())
    {
        sol::error err = proresult;
        sol::call_status status = proresult.status();

        return SetError(LuaErrorType::EXECUTE_ERROR, file, ("status:{} err:{}", sol::to_string(status), err.what()));
    }

    return RET_SUCCESS;
}


int LuaRuntime::ExecuteScript(const std::string& sript_str)
{
    ClearError();
    m_exec_thdid = std::this_thread::get_id();

    // 执行lua脚本
    auto proresult = m_lua.safe_script(sript_str, &sol::script_pass_on_error);

    std::string error;

    if (!proresult.valid())
    {
        sol::error err = proresult;
        sol::call_status status = proresult.status();

        return SetError(LuaErrorType::EXECUTE_ERROR, "script", ("status:{} err:{}", sol::to_string(status), err.what()));
    }

    return RET_SUCCESS;
}


void LuaRuntime::ResetState()
{

}


std::string LuaRuntime::GetLuaFunctionName(const std::string & file_name)
{
    std::string str_func_name;
    auto n_pos_end = file_name.rfind('.');
    auto n_pos_beg = file_name.rfind('/');
    if (n_pos_beg == std::string::npos)
    {
        n_pos_beg = file_name.rfind('\\');
    }

    if (n_pos_beg == std::string::npos)
    {
        n_pos_beg = 0;
    }
    else
    {
        n_pos_beg += 1;
    }

    if (n_pos_end == std::string::npos)
    {
        n_pos_end = file_name.length();
    }
    if (n_pos_end > n_pos_beg)
    {
        str_func_name = file_name.substr(n_pos_beg, n_pos_end - n_pos_beg);
    }

    return str_func_name;
}

int LuaRuntime::SetError(LuaErrorType type, const std::string& source, const std::string& message)
{
    m_last_error.type   = type;
    m_last_error.source = source;
    m_last_error.msg    = message;

    return RET_FAILED;
}





