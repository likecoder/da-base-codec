cmake_minimum_required(VERSION 3.10)
project(base64_codec VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 编译选项
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# 头文件目录
include_directories(include)

# 源文件
set(SOURCES
    src/base64.cpp
)

# 编译静态库
add_library(base64_static STATIC ${SOURCES})
set_target_properties(base64_static PROPERTIES OUTPUT_NAME "base64")

# 编译动态库
add_library(base64_shared SHARED ${SOURCES})
set_target_properties(base64_shared PROPERTIES OUTPUT_NAME "base64")

# 示例程序
add_executable(base64_example example/example.cpp)
target_link_libraries(base64_example PRIVATE base64_static)

# 单元测试
enable_testing()
add_executable(base64_test test/test_base64.cpp)
target_link_libraries(base64_test PRIVATE base64_static)
add_test(NAME base64_test COMMAND base64_test)

# 安装目标
install(TARGETS base64_static base64_shared
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY include/ DESTINATION include)
