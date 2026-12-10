cmake_minimum_required(VERSION 3.20)
project(lab_03 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /EHsc)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.15.2
    )
    FetchContent_MakeAvailable(googletest)
endif()

add_library(lab03_lib src/color_rgb.cpp src/color_rgb_set.cpp)
target_include_directories(lab03_lib PUBLIC include)

add_executable(lab03_main src/main.cpp)
target_link_libraries(lab03_main PRIVATE lab03_lib)

add_executable(lab_03_tests test/color_rgb_set_test.cpp)
target_link_libraries(lab_03_tests PRIVATE lab03_lib GTest::gtest_main)
enable_testing()
add_test(NAME Lab03Tests COMMAND lab_03_tests)
