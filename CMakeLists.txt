cmake_minimum_required(VERSION 3.15)
project(TinyJson VERSION 1.0.0 LANGUAGES CXX)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ============ 动态库配置 ============
add_library(TinyJson SHARED
    src/TinyJson.cpp
)

target_include_directories(TinyJson PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Windows: 导出符号
if(WIN32)
    target_compile_definitions(TinyJson PRIVATE TINYJSON_EXPORTS)
endif()

# ============ 静态库配置 ============
add_library(TinyJson_static STATIC
    src/TinyJson.cpp
)

target_include_directories(TinyJson_static PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 设置静态库的输出名称
set_target_properties(TinyJson_static PROPERTIES OUTPUT_NAME "TinyJson_s")

# 静态库不需要导出宏
if(WIN32)
    target_compile_definitions(TinyJson_static PUBLIC TINYJSON_STATIC)
endif()

add_subdirectory(test)
