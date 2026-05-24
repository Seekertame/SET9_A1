cmake_minimum_required(VERSION 3.28)
project(SET9_A1)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_compile_options(-O2 -Wall -Wextra)


add_executable(A1q "CF packages/A1q.cpp")
add_executable(A1r "CF packages/A1r.cpp")
add_executable(A1rq "CF packages/A1rq.cpp")
add_executable(A1m "CF packages/A1m.cpp")

add_executable(experiment
        main.cpp
        string_generator.cpp
        string_generator.h
        string_sort_tester.cpp
        string_sort_tester.h
        sort_result.h
)
