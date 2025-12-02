cmake_minimum_required(VERSION 3.10)
project(base64-codec VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 设置编译选项
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# 包含头文件目录
include_directories(include)

# 库源文件
set(LIB_SOURCES src/base64.cpp)

# 创建静态库
add_library(base64 STATIC ${LIB_SOURCES})

# 设置库的头文件位置
set_target_properties(base64 PROPERTIES
    PUBLIC_HEADER include/base64/base64.h
)

# 命令行工具
add_executable(base64-tool src/main.cpp)

# 链接库
target_link_libraries(base64-tool base64)

# 测试程序
add_executable(base64-test tests/test_base64.cpp)

target_link_libraries(base64-test base64)

# 安装目标
install(TARGETS base64
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    PUBLIC_HEADER DESTINATION include/base64
)

install(TARGETS base64-tool
    RUNTIME DESTINATION bin
)