cmake_minimum_required(VERSION 3.30)

cmake_policy(SET CMP0168 NEW)

project(ListUnitTests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.8.1
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(Catch2)

add_executable(
    list_tests
    list_tests.cpp
    List.h
)

target_link_libraries(
    list_tests
    PRIVATE Catch2::Catch2WithMain
)

enable_testing()

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)

include(Catch)

catch_discover_tests(list_tests)
