cmake_minimum_required(VERSION 3.14)
project(cw-custom-datastructures LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(cw_custom_datastructures INTERFACE)
target_include_directories(cw_custom_datastructures INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

