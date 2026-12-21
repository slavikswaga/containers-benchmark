cmake_minimum_required(VERSION 3.14)
project(containers_benchmark CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()
set(CMAKE_CXX_FLAGS_RELEASE "-O2 -DNDEBUG")

option(ENABLE_COVERAGE "Enable coverage" OFF)
if(ENABLE_COVERAGE)
    add_compile_options(-fprofile-arcs -ftest-coverage -O0)
    add_link_options(-fprofile-arcs -ftest-coverage)
endif()

include(FetchContent)

FetchContent_Declare(
    googlebenchmark
    GIT_REPOSITORY https://github.com/google/benchmark.git
    GIT_TAG        v1.9.5
)
set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
FetchContent_MakeAvailable(googlebenchmark)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(bm_test main.cpp)
target_include_directories(bm_test PRIVATE
    include
    ${CMAKE_CURRENT_SOURCE_DIR}/boost
)
target_link_libraries(bm_test PRIVATE
    benchmark::benchmark
    benchmark::benchmark_main
)

enable_testing()

add_executable(tests ctest_containers.cpp)
target_include_directories(tests PRIVATE
    include
    ${CMAKE_CURRENT_SOURCE_DIR}/boost
)
target_link_libraries(tests PRIVATE
    gtest_main
    benchmark::benchmark
)
target_compile_features(tests PRIVATE cxx_std_20)

include(GoogleTest)
gtest_discover_tests(tests)