--故障处理 对电机进行上电复位
-- require("ids")
require("cpp_if")
-- require("defs")
-- require("camera_if")
-- require("imagehandle_if")

ab = 2

function test_10(para)

    debug_print(" para ",para);
	
	if(para == 0) then
		post_back(POSTBACK_FOCUS_10X_VALUE,999999)
	elseif(para == 1)
	then
		post_back(POSTBACK_FOCUS_10X_VALUE,888888)
	elseif(para == 2)
	then
		post_back(POSTBACK_FOCUS_10X_VALUE,777777)
	else
	end

end

function angle_1()

	post_back(POSTBACK_FOCUS_10X_VALUE,999999,111111)

end

function angle_2()

	post_back(POSTBACK_10X_COORDINATE2,999999,111111)

end
function angle_3()

	post_back(POSTBACK_10X_PIXELOFFSET,999999)

end

function scan()

	post_back(POSTBACK_SCAN_STARTPOS,999999,999999,999999,999999)

end

function returnDiffer()
	post_back(POSTBACK_XYZRETURNDIFF_X,999999)
end

function switch()
 	post_back(POSTBACK_100XCHANGE_COMPENSATE,999999,888888,777777,666666)
end

function A()
	debug_print("A:start")
	--tth()
	motor_rst(1)
	--SetExposureAuto(1)
	sleep(3)
	debug_print("A:end")
end

function B()
	debug_print("B:start")
	sleep(5)
	focus(1)
	debug_print("B:end")
end

-- CA_DATA_UNSTORE        = 10001  	  -- 图片不以任何形式存储
-- CA_PROCESSDATA_STORE   = 10002        -- 过程数据本地保存   过程数据文件夹
-- CA_PRODUCTDATA_STORE   = 10003        -- 产品数据本地保存   产品文件夹
-- CA_DATA_CACHE          = 10004        -- 数据缓存  -- 此选项必须对应缓存结束处理

-- -- 图像采集类型
-- CI_SR           	   = 30001		  -- 血膜区域定位
-- CI_WL              	   = 30002		  -- 白细胞定位
-- CI_WBC             	   = 30003		  -- 白细胞拍摄
-- CI_RBC             	   = 30004		  -- 红细胞拍摄
-- CI_PLTPRO          	   = 30004		  -- pltpro拍摄
	
-- -- 缓存图像存储设置 扩展项		
-- CACHEDATA_UNSTORE      = 20001        -- 缓存图像不存储
-- CACHEDATA_SELECTSTORE  = 20002        -- 缓存图像挑选的存储
-- CACHEDATA_STORE        = 20003        -- 缓存图像都存储     



function tccTest()

	print("tccTest start")
		--upload_error(0)
	--upload_error(0507001)
	--post_back(POSTBACK_RECYCLEBOX_STATUS,1,1,0)
	--post_back(POSTBACK_RECYCLEBOX_STATUS,2,0,1)

	--get_slidepos()
	--scanner_cmd(SCANNER_SCANCMD,5)

    --for i = 1,1,10 do
	--	inject_test(false, 1,2,3,4,5,6)
	--end
	--query_storedvalue(IDS_COMPENSATE)

	--grabtypeset(CI_RBC)
	--grabparaset(1,  CA_PROCESSDATA_STORE)
	--BlackDotCal() 
	--focusfinish(1,CI_USAGE_SEARCH, CACHEDATA_STORE)

	--val = query_config(POSTBACK_SCAN_STARTPOS)
	--debug_print("-----2--",val)
	--run("A",nil,"B")    -- 并行，同时调用调用算清晰度值算法
	--debug_print("-----1--")
	--upload_error(0)
	--inject_test(false, 1)
	
	--generate_sample_storage_path(555)
	--
	--grabtypeset(CI_WBC)
	--grabparaset(20,  CA_DATA_CACHE)
	--focus(20)  
	--result = focusfinish(6,CI_USAGE_LOCATE, CACHEDATA_STORE)
	--
	--debug_print("result", result[1][1])
	
	-- 取相机图 张数  指定所取图片是否存在本地
	-- grabparaset(2,   CI_CACHE)
	-- focus(1)  
	-- focusfinish(1,CI_USAGE_LOCATE,1)	
	
	-- inject_test(true, 1)
	 -- inject_test(false, 1,2,3)
	 -- inject_test(true, 1)
		 
	--run("A",nil,"B")
	-- grabparaset(2,   CI_CACHE)
	-- focus(2)
	-- focusfinish(1,CI_USAGE_LOCATE)
	

	--query_order(1,1)
    --ttt()
	--post_back(POSTBACK_CACHE_SLIDEPOS,1,2,3,4)
	
	-- 取相机图 张数  指定所取图片是否存在本地
	-- grabparaset(2,   CI_LOCAL_UNSTORE)

	-- for i = 1,1,1 do
		-- focus(1)   						-- 调用算清晰度值算法
		-- run("focus",1,nil,"focus",1)    -- 并行，同时调用调用算清晰度值算法
	-- end
	
	--get_motor_encoder_pos(100)
	-- OilJudgment()
	-- JitterJudgment()
	-- grabparaset(1,CI_LOCAL_STORE)
	-- WbcRecognition100x()
	-- wblocation()
	-- FindRegion100x(10)
	-- findregion(120,450000)
	--get_sensor_value(1, 2)
	--get_sensor_range(1, 2)
	
	--set_sensor_range(1,2,3,4)
	
	--set_sensor_alarm_switch(1,2,3)
	
	--set_microscope_light_current(1,2,3)
	--get_microscope_light_current(1,2)
	--set_microscope_light_switch(1,2,3)
	--get_microscope_light_switch(1,2)
	--set_beer_mode(1,2,3)
	--get_beer_mode(1,2)
	--set_dev_led_mode(1,2,3)
	--get_dev_led_mode(1,2)
	--set_pwm_level(1,2,3)
	--get_pwm_level(1,2)
	--get_sv_state(1,2)
	--get_oc_state(1,2)
	--get_floart_state(1,2)
	-- set_sv_state(1,2,3)
	-- handle_module_station_move_withoutsrc(1,2,3,4,5,6)
	-- handle_module_station_move_withsrc(1,2,3,4,5,6,7)
	-- handle_motor_station_move_withoutsrc(1,2,3,4)
	-- handle_motor_station_move_withsrc(1,2,3,4,5)
	
	-- set_motor_station(1,4,5,6,7,8,9)
	-- set_motor_para(1,2,3,4,5,6,7,8,9,10,11)
	-- handle_motor_uniform_speed_move(1,2,3,4,5)
	--handle_motor_speed_move(1,2,3,4)
	--handle_motor_step_move(1,2,3,4,5)
	--stop_motor(1,2)
	--get_motor_abs_pos(10)
	--post_back(POSTBACK_FOCUS_10X_VALUE,1,2.2,3.33,"5555")
	
	-- debug_print("getio---222")
	-- debug_print("getio---",get_io(1))
	-- handle_motor_step_move(no,step,speed,acc,timeout_s)
	--handle_motor_step_move(1,10)
	--handle_module_station_move_withsrc(1,2,3,60,9,9,9,9)
	-- handle_module_station_move_withoutsrc(1,2,4,5,6,30)
	
	-- handle_motor_station_move_withoutsrc(1,3,5)
	-- handle_motor_station_move_withsrc(1,2,3,4)


-- motorid,dst_pos,max_speed,src_pos,timeout_s)

-- motorid,dst_pos,max_speed,src_pos,timeout_s

	-- handle_motor_station_move(1,2,3)
	-- handle_motor_station_move(1,2,3,4)
	
	-- handle_module_station_move()
	
	-- 设置电机工位
	-- post_back(CMS_REPORT_FOCUS_10X_VALUE,10)
	-- post_back(CMS_REPORTMSG_END,1,2.5,333)
	-- grabcontrol(1)
	-- grabparaset(5,CI_CACHE | CI_LOCAL_STORE)
	-- focus(5)
	-- focusfinish()
	-- SetBinningHorizontalMode(0)
	-- SetBinningHorizontal(2)
	-- SetBinningVerticalMode(0)
	-- SetBinningVertical(2)

     -- local instance = LuaValue.GetInstance();

	
	 
		-- grabcontrol(1)
		-- number = 10
		-- grabparaset(number,CI_LOCAL_STORE)
		-- paras = FindRegion100x(number)
		-- instance:InsertTableValue("paras",paras[1])
		-- paras = instance:GetTableValue("paras")
		-- debug_print("paras111",paras)
		
		-- SetTriggerMode(1)
		-- FlushQueue()
		-- SetTriggerMode(0)
		-- number =15
		-- grabparaset(number,CI_LOCAL_STORE)
		-- paras2 = FindRegion100x(number)
		
		-- instance:InsertTableValue("paras",paras2[1])
		-- paras = instance:GetTableValue("paras")
		
		-- debug_print("paras222",paras)
		-- grabcontrol(0)

	-- if(value %2 ~= 0) then
		-- grabcontrol(1)
		-- grabparaset(10,CI_LOCAL_STORE)
		-- focus(10)
		-- SetTriggerMode(1)
	-- else
		-- SetTriggerMode(0)
		-- grabparaset(10,CI_LOCAL_STORE)
		-- focus(10)
		-- grabcontrol(0)
	-- end
	-- value = value + 1
	
	-- debug_print(11111111111111)

	-- debug_print(22222222222222)
	-- grabcontrol(0)

	
	-- 快速拍照
	-- FastShoot(20)
	-- grabcontrol(1)
	-- grabtrigger(1)
	
	-- grabparaset(1,CI_LOCAL_STORE)
	-- onlygrabimage(1)
	-- FastFocus()
	
	
	-- local x={1,3,4}
	-- local y={4,5,6}
	-- local z={7,8,9}
	-- PlaneFit(x,y,z)
	
    -- -- run("D",nil,"C")
    -- -- debug_print("22")
    -- debug_print("tccTest Start ");



	 -- -- local value = LuaValue.GetInstance():GetTableValue("tab1")
	 
     -- -- debug_print(" after 777", value);
	 
    -- debug_print("tccTest end ");

    -- debug_print(" after %d",  LuaValue.GetInstance():GetTableValue("tab1s"));
    -- debug_print(" after %d",  LuaValue.GetInstance():GetFloatValue("tab1s"));
    -- LuaValue.GetInstance():ClearValue();
    -- debug_print(" after %d",  LuaValue.GetInstance():GetTableValue("tab1s"));
    -- debug_print(" after %d",  LuaValue.GetInstance():GetFloatValue("tab1s"));
	--local stime	= os.clock()
	--debug_print("timeout Once: ");
	--local timeout = (os.clock()- stime)
	--debug_print("timeout Once:%d",timeout);

	--luavar = run("grabparaset",20,CI_LOCAL_STORE,nil,"focus",20)

	--debug_print("algvalue",luavar.algvalue[1]);

	--debug_print("3 value",a);

	-- ROI设置
	-- devicecontrol(1)
    -- SetWidth(1024)
    -- SetHeight(768)
    --onlygrabimage(numbers)
	-- run("C",nil,"sleep",0.2)
	-- focusfinish(1)
	-- run("C",nil,"sleep",0.2)
	-- focusfinish(1)
	-- grabparaset(50,CI_LOCAL_STORE)
	-- focus(50)

-- debug_print(get_io(3001))

-- for i = 1,1000000,1 do
-- debug_print(get_motor_pos(56))
-- get_io(3001)
-- set_io(3001,1)
-- motor_step(56,0,10000)
-- get_motor_para(56)
--  end

-- SetExposureAuto("Off")	          -- 固定曝光 
-- SetExposureTime(1000)		      -- 曝光时间100
-- SetAcquisitionFrameRate(100)	  -- 帧率 1s/100张
-- SetBalanceWhiteAuto("Off")        -- 白平衡
-- SetBalanceRatioSelector("Red")    -- 白平衡通道选择
-- SetBalanceRatio(2.00)             -- 白平衡系数
-- SetBalanceRatioSelector("Green")  -- 白平衡通道选择
-- SetBalanceRatio(1.00)             -- 白平衡系数
-- SetBalanceRatioSelector("Blue")   -- 白平衡通道选择
-- SetBalanceRatio(1.50)             -- 白平衡系数
-- --拍基底图片
-- grabparaset(1,CI_LOCAL_STORE)
-- SetBaseMent()

-- --图片质量控制
-- grabparaset(1,CI_LOCAL_STORE)
-- DataQualityControl10x()

-- PLT模式
--grabparaset(1,CI_LOCAL_STORE)
--  a=PltProMode()

--	SetOffsetX(136)
--	SetOffsetY(0)
--  SetWidth(1872)
--  SetHeight(2)

    -- SetExposureAuto("Off")	      -- 固定曝光 
    -- SetExposureTime(200)		      -- 曝光时间1000 us
    -- SetAcquisitionFrameRate(200)    -- 帧率 1s/10张

	--onlygrabimage(20)



		-- grabparaset(1,CI_CACHE)
	    -- focus(1)


	--focusfinish(2)

--	onlygrabimage(10)

-- 聚焦
-- debug_print("CI_LOCAL_STORE_CACHE",CI_LOCAL_STORE_CACHE)
-- grabparaset(5,CI_CACHE) -- 采集参数设置 
-- focus(5)
-- focusfinish()

-- 找区域
-- grabparaset(1,CI_LOCAL_STORE)          -- 采集参数设置 
-- value = findregion()
-- debug_print("value",value[1][1])

-- 定位
-- grabparaset(1,CI_LOCAL_STORE) -- 采集参数设置 
-- value = wblocation()
-- debug_print("value",value[1])
-- debug_print("value2",value[2])
-- debug_print("value3",value[3])
end

function cms_motor_rst_pwr()
  sleep(0.01)
  motor_step(60,1000,50000)
end
