cmake_minimum_required(VERSION 3.16)
project(CricketEngine CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(loader
    src/main.cpp
    src/loader.cpp
    src/dictionary.cpp
    src/table.cpp)
add_executable(answer_questions
    tests/answer_questions.cpp
    src/table.cpp
    src/dictionary.cpp)


add_executable(time_kohli
    tests/time_kohli.cpp
    src/table.cpp
    src/dictionary.cpp)
    
target_include_directories(loader PRIVATE third_party)



add_executable(query src/query.cpp src/table.cpp src/dictionary.cpp)
