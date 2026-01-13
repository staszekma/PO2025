cmake_minimum_required(VERSION 3.10)
project(PID_Regulator_SM VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# make heder libraly
add_library(PIDLib INTERFACE)

target_include_directories(PIDLib INTERFACE 
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<INSTALL_INTERFACE:include>"
)

# add directory with examples
add_subdirectory(examples)
#turn on "throw"
target_compile_definitions(PIDLib INTERFACE USE_EXCEPTIONS)