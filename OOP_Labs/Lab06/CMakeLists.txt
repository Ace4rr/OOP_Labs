cmake_minimum_required(VERSION 3.20)
project(lab_06 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /EHsc)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -g -fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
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

add_library(lab06_lib
    src/entities.cpp
    src/filters.cpp
    src/registries.cpp
    src/repository.cpp
    src/services.cpp
    src/console_menu.cpp
)
target_include_directories(lab06_lib PUBLIC include)

add_executable(lab06_main src/main.cpp)
target_link_libraries(lab06_main PRIVATE lab06_lib)

add_executable(lab_06_tests test/store_test.cpp)
target_link_libraries(lab_06_tests PRIVATE lab06_lib GTest::gtest_main)
enable_testing()
add_test(NAME Lab06Tests COMMAND lab_06_tests)
