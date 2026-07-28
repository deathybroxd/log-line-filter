cmake_minimum_required(VERSION 3.16)
project(log-line-filter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

add_library(loglinefilter_lib 
    src/LogLineFilter.cpp
    src/LogSystem.cpp
)

target_include_directories(loglinefilter_lib PUBLIC include)
target_compile_options(loglinefilter_lib PRIVATE -Wall -Wextra)

add_executable(log-line-filter main.cpp)
target_link_libraries(log-line-filter PRIVATE loglinefilter_lib)

# make run
add_custom_target(run 
    COMMAND ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/log-line-filter
    DEPENDS log-line-filter
)

# make val
add_custom_target(val
    COMMAND valgrind ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/log-line-filter
    DEPENDS log-line-filter
)

#[[
enable_testing()

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_subdirectory(tests)
]]