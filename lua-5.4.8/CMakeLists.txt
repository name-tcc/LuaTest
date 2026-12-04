cmake_minimum_required(VERSION 3.10)
project(liblua)

# Lua 源码配置
set(LUA_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)

file(GLOB LUA_SOURCES "${LUA_SRC_DIR}/*.c")

list(FILTER LUA_SOURCES EXCLUDE REGEX ".*lua\\.c$")
list(FILTER LUA_SOURCES EXCLUDE REGEX ".*luac\\.c$")

# 生成静态库
add_library(${PROJECT_NAME} STATIC ${LUA_SOURCES})

# 链接当前库
target_include_directories(${PROJECT_NAME} PUBLIC 
                                          ${PROJECT_SOURCE_DIR}/src)

