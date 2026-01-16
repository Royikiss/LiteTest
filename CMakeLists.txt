cmake_minimum_required(VERSION 3.12)

project(LiteTest C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(LITETEST_BUILD_EXAMPLES "Build LiteTest examples" ON)

add_library(litetest
    src/lite_test.c
    src/lite_test_port.c
)

target_include_directories(litetest
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(LITETEST_BUILD_EXAMPLES)
    add_executable(my_test
        examples/main.c
    )

    target_link_libraries(my_test PRIVATE litetest)
endif()
