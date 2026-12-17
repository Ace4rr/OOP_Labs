cmake_minimum_required(VERSION 3.20)
project(lab_05 LANGUAGES CXX)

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

add_library(lab05_lib
    src/book.cpp
    src/book_criterion.cpp
    src/book_selection.cpp
    src/book_tree.cpp
)
target_include_directories(lab05_lib PUBLIC include)

add_executable(lab05_main src/main.cpp)
target_link_libraries(lab05_main PRIVATE lab05_lib)

add_executable(lab_05_tests test/book_tree_test.cpp)
target_link_libraries(lab_05_tests PRIVATE lab05_lib GTest::gtest_main)
enable_testing()
add_test(NAME Lab05Tests COMMAND lab_05_tests)
