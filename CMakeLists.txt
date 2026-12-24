cmake_minimum_required(VERSION 3.16)
project(CricketEngine CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(loader src/main.cpp src/loader.cpp)
add_executable(dictionary_test src/dictionary.cpp)
target_include_directories(loader PRIVATE third_party)