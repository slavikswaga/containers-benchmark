cmake_minimum_required(VERSION 3.14)
project(containers_benchmark CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()
set(CMAKE_CXX_FLAGS_RELEASE "-O2 -DNDEBUG")

include(FetchContent)

FetchContent_Declare(
    googlebenchmark
    GIT_REPOSITORY https://github.com/google/benchmark.git
    GIT_TAG        v1.9.5
)


set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)

FetchContent_MakeAvailable(googlebenchmark)

add_executable(bm_test main.cpp)
target_include_directories(bm_test PRIVATE include)
target_link_libraries(bm_test PRIVATE
    benchmark::benchmark
    benchmark::benchmark_main
)