cmake_minimum_required(VERSION 3.15)
project(TinyJsonTest)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find static library
find_library(TINYJSON_LIB NAMES TinyJson_s REQUIRED
    PATHS "C:/Users/19539/Desktop/TinyJson/build/Debug"
)

add_executable(test_parser main.cpp)
target_link_libraries(test_parser PRIVATE ${TINYJSON_LIB})
target_include_directories(test_parser PRIVATE ../include)

# Must define TINYJSON_STATIC when linking against static library
target_compile_definitions(test_parser PRIVATE TINYJSON_STATIC)
