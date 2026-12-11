------------------------ C++接口 -----------------------------------------
--_sleep_ms(time_ms,interruptible)                                  --阻塞 参数2为能否中断标识
--_run_tb({{"funcname1",par1,par2},{"funcname2",par11,par22}})      --并行
--_debug_print("text1","text2",...)                                 --打印
--_imm_op(msgid,timeout_ms,{...})                                   --立即执行 设备
--_timing_op("funcname",time_st_ms,time_en_ms,{...})                --定时执行函数 funcname
--_trans_to_dcs(cmsdcs_msgid,datetype,{...})                        --与dcs交互
--_start_run_timeseries()                                           --开始执行基础时序
--_set_key("key",val)                                               --
--_get_value("key")                                                 --
--_get_orderid()                                                    --获取orderid
--_post_working_data(datatype,...)                                  --上报工作数据
--_is_canceled()                                                    --是否取消
--_start_add_timeseries_task()                                      --开始添加时序任务
--_trans_to_cms(msgid,{...})                                        --调用cms
--_handle_global_variable(var_flag,key,val)                         --操作全局变量字典值var_flag:删<1>,增改<2>,查<3> key转换为字符串作为内建map的键

--相机接口
--_device_control(cmd)                      -- 相机设备控制开关 1 开 0关
--_grab_image(totaltimes,numbers,cmd = 1，model = 1)   -- 是否采集图像,用于聚焦 , 时间  采集则传递数量 1 开始采集 0 停止采集  model  0 数量采集 1 连续采集
--_find_region()                            -- 根据聚焦图像判断当前位置                         
------------------------ 基础定义 -----------------------------------------

-- 数量0
ZERO = 0

--毫秒
MS = 1000

-- float精度
FLOATPRE = 1000000

function to_int( val )
    return math.floor(val)
end

-- 打印日志
function debug_print( ... )
    if(_debug_print) then
        _debug_print(...)
    else
        print(...)
    end
end

function wirte_reg(addr, val)

end

function test_function()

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


