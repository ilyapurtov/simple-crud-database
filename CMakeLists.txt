cmake_minimum_required(VERSION 4.0)
project(simple_database)

set(CMAKE_CXX_STANDARD 20)

add_executable(simple_database main.cpp
        database.cpp
        database.h
        user_database.h
        user.h)
