cmake_minimum_required(VERSION 3.10)
# Set the project name
project("LuaTest3")

set(CMAKE_BUILD_TYPE Debug)
if(NOT CMAKE_BUILD_TYPE)   # 没在编译时 CMAKE_BUILD_TYPE 就默认为Release
    set(CMAKE_BUILD_TYPE Release CACHE STRING "set build type to Release")
endif()

FILE(GLOB HEADER_FILES CONFIGURE_DEPENDS   *.h;*.hpp;*.hxx;*.h++;*.hxx)
FILE(GLOB SOURCE_FILES CONFIGURE_DEPENDS   *.c;*.cpp;*.cxx;*.cc;*.cxx)        

message(STATUS "Header files:" ${HEADER_FILES})
message(STATUS "SOURCE_FILES files:" ${SOURCE_FILES})

# 语言标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTESIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/lua-5.4.8)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/fmt-master)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/magic_enum-master)


# 添加可执行文件
add_executable(${PROJECT_NAME} ${HEADER_FILES} ${SOURCE_FILES})

# 设置vs调试属性 为最顶层cmakelists.txt路径
set_target_properties(${PROJECT_NAME} PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")   

#target_link_options(${PROJECT_NAME} PRIVATE
#    $<$<CONFIG:Debug>:/SUBSYSTEM:CONSOLE>
#    $<$<CONFIG:Release>:/SUBSYSTEM:WINDOWS>
#)

#添加链接库
target_link_libraries(${PROJECT_NAME} PUBLIC 
                                                liblua
                                                fmt::fmt)

#添加头文件
target_include_directories(LuaTest3 PUBLIC 
                                            ${CMAKE_CURRENT_SOURCE_DIR}/sol2-3.3.0/include
                                            ${CMAKE_CURRENT_SOURCE_DIR}/magic_enum-master/include)

