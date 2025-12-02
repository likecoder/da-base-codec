cmake_minimum_required(VERSION 3.10)

project(base64 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 编译选项
if(MSVC)
    add_compile_options(/W4 /O2)
else()
    add_compile_options(-Wall -Wextra -O3)
endif()

# 创建Base64库
add_library(base64 STATIC
    base64.cpp
    base64.h
)

# 创建测试程序
add_executable(base64_test
    main.cpp
)

target_link_libraries(base64_test PRIVATE base64)

# 安装目标
install(TARGETS base64
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(FILES base64.h DESTINATION include)
