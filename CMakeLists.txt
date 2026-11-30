cmake_minimum_required(VERSION 3.23)
if(POLICY CMP0156)
    cmake_policy(SET CMP0156 NEW)
endif()
project(grain VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    set(GRAIN_MIN_CXX_COMPILER_VERSION 14)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    set(GRAIN_MIN_CXX_COMPILER_VERSION 18)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
    set(GRAIN_MIN_CXX_COMPILER_VERSION 17)
else()
    message(FATAL_ERROR
        "Unsupported C++ compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}. "
        "Use GCC 14+, Clang 18+, or Apple Clang 17+ (Xcode 16.3+).")
endif()

if(CMAKE_CXX_COMPILER_VERSION VERSION_LESS GRAIN_MIN_CXX_COMPILER_VERSION)
    message(FATAL_ERROR
        "${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION} is too old. "
        "This project requires GCC 14+, Clang 18+, or Apple Clang 17+ (Xcode 16.3+).")
endif()

option(KCORE_BUILD_TESTS "Build kcore tests" OFF)
option(KCORE_BUILD_SANDBOX "Build kcore sandbox" OFF)
option(KCORE_ENABLE_PROFILING "Enable profiling instrumentation" ON)

add_subdirectory(external/kcore)
add_subdirectory(src/lib)
add_subdirectory(src/cli)
