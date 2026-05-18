cmake_minimum_required(VERSION 4.2)
project(cpp_hash)

set(CMAKE_CXX_STANDARD 14)

add_executable(cpp_hash
        main.cpp)

configure_file(estudiantes.csv estudiantes.csv COPYONLY)
