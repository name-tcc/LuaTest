------------------------ Lua接口:供外部使用 httplib,debug等 -----------------------------------------
             
------------------------ 基础定义 -----------------------------------------

function support_function()

    return [[awg_dac_read: 读取awg dac寄存器 eg. awg_dac_read(0x1)
awg_dac_write: 写入awg dac寄存器 eg. awg_dac_write(0x1, 0x1234)
awg_read: 读取awg寄存器 eg. awg_read(0x1)
awg_write: 写入awg寄存器 eg. awg_write(0x1, 0x1234)
dump_adc_registers: dump adc寄存器 eg. dump_adc_registers()
dump_all_registers: dump所有寄存器 eg. dump_all_registers()
dump_awg_registers: dump awg寄存器 eg. dump_awg_registers()
dump_hmc7044_registers: dump hmc7044寄存器 eg. dump_hmc7044_registers()
dump_pro_hmc7044_registers: dump pro hmc7044寄存器 eg. dump_pro_hmc7044_registers()
get_debug_variants: 获取debug变量 eg. get_debug_variants()
get_logger_switcher: 获取logger开关 eg. get_logger_switcher()
lua_log: 打印日志  eg. lua_log(LogLevel.Info, "hello world")
pcie_unit.read_reg: 读取pcie寄存器 eg. pcie_unit.read_reg(0x1000)
pcie_unit.readback_reg: 读取pcie寄存器并返回 eg. pcie_unit.readback_reg(0x1000)
pcie_unit.write_reg: 写入pcie寄存器 eg. pcie_unit.write_reg(0x1000, 0x1234)
reload_scripts: 重新加载所有lua脚本
set_debug_variants: 设置debug变量 eg. set_debug_variants("debug_variants")
set_logger_switcher: 设置logger开关 eg. set_logger_switcher(LogSwitcherID.LOG_SWITCHER_DRV, 1)]]

end

-- 睡眠等待
function sleep( time_s ,interruptible)
    interruptible = interruptible or 0
    if(interruptible > 0) then
        interruptible = 1
    end
    _sleep_ms(to_int(time_s*MS),interruptible)
end

-- 并行
function run(...)
    local all_params = {}
    local one_func_param = {}
    for i=1,select("#",...) do
        local val = select(i,...)
        if(val ~= nil) then
            table.insert( one_func_param, val )
        elseif(#one_func_param > 0) then
            table.insert( all_params, one_func_param )
            one_func_param = {}
        else
            one_func_param = {}
            --error
            error("run param error")
        end
    end

    if(#one_func_param > 0) then
       table.insert( all_params, one_func_param )
    end
    return _run_tb(all_params)

end


