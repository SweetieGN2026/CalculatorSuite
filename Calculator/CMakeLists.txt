cmake_minimum_required(VERSION 4.3)
project(Calculator)

set(CMAKE_CXX_STANDARD 17)

add_executable(Calculator main.cpp
        Calculator.h
        Calculator.cpp)
