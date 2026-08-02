cmake_minimum_required(VERSION 3.16)
project(CloudExifyScholarCommandCenter VERSION 2.0 LANGUAGES CXX)

add_executable(student_system main.cpp)
target_compile_features(student_system PRIVATE cxx_std_17)

if(MSVC)
    target_compile_options(student_system PRIVATE /W4)
else()
    target_compile_options(student_system PRIVATE -Wall -Wextra -pedantic)
endif()
