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

-- 执行函数
function imm_op(msgid,cid,timeout_s,...)

    if(nil == msgid or nil == cid or nil == timeout_s) then
        debug_print("msgid:",msgid," cid:",cid,"timeout_s:",timeout_s)
    end

    local params = {}

    if(cid > 0) then
        table.insert( params, cid)
    end

    for i=1,select("#",...) do
        local val = select(i,...)
        table.insert( params, val)
    end
	
	
    return _imm_op(msgid,to_int(timeout_s*MS),params)
end

function post_back(msg_type , ...)

    debug_print("post_back")
	
    local params = {}

    if( msg_type == nil ) then
         debug_print("msg_type is nil")
    end

    for i=1,select("#",...) do
        local val = select(i,...)
        table.insert( params, val)
    end

    return _post_back(msg_type,params)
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

function camera_cmd(cmd,paraname,...)
    
    if(cmd == nil) then
      debug_print("cmd:",cmd) 
    end

    if(paraname == nil) then
       paraname=""
    end

    local params={}
    
    for i=1,select("#",...) do
        local val = select(i,...)
        table.insert( params, val)
    end
   
    return _camera_cmd(cmd, paraname, params)
end

function cameraimage_handle(imagehandle,usenumbers, ...)

    local params={}
    
    for i=1,select("#",...) do
        local val = select(i,...)
        table.insert( params, val)
    end

    return _cameraimage_handle(imagehandle,usenumbers,params)
end

function scanner_handle_cmd(cmd, timeout_s)
    
	if(cmd == nil) then
      debug_print("cmd:",cmd) 
    end

    return _scanner_cmd(cmd, timeout_s * MS)
end

-- 处理订单 特有id  处理类型 
function handle_order( slideId, handle_type, ... )

    local params={}
    
    for i=1,select("#",...) do
        local val = select(i,...)
        table.insert( params, val)
    end
	
	-- 处理订单
	return _handle_order(slideId, handle_type, params)
end

function generate_sample_storage_path(slideId)
	
	-- 生成样本路径
	_generate_sample_path(slideId)

end

function inject_test(isEmergency , ...)

   local params={}
   
   if(isEmergency == 1) then
   
      table.insert( params, 0)
	  
	 _inject_test(isEmergency,params)
   end
   

       
   for i=1,select("#",...) do
       local val = select(i,...)
       table.insert( params, val)
   end
   
   
   return _inject_test(isEmergency, params)

end

function upload_error(errcode)

	-- 上传错误码 现在默认急停
	return _upload_error(errcode)
end

function query_config(nConfigType,  configName)
   
    return _query_config(nConfigType, configName)
end

