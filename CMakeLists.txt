cmake_minimum_required(VERSION 3.16)
project(cross_mcu_temperature LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(temperature_demo
    src/main.cpp
    src/simulated/temperature.cpp
    src/sensor/temperature/temperature.cpp
    src/gui/display.cpp
    src/network/publisher.cpp
)

target_include_directories(temperature_demo PRIVATE src)

if (MSVC)
    target_compile_options(temperature_demo PRIVATE /W4 /WX)
else()
    target_compile_options(temperature_demo PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()