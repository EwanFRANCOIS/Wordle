cmake_minimum_required(VERSION 4.4)
project(Wordle)

set(CMAKE_CXX_STANDARD 20)

add_executable(Wordle main.cpp)

configure_file(FrenchWordsList ${CMAKE_CURRENT_BINARY_DIR}/FrenchWordsList COPYONLY)