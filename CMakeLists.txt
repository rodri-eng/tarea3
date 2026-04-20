cmake_minimum_required(VERSION 4.0)
project(tarea3)

set(CMAKE_CXX_STANDARD 20)

add_executable(tarea3 main.cpp
        Entity.cpp
        Entity.h
        CommandCenter.cpp
        CommandCenter.h)
