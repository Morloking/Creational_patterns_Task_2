cmake_minimum_required (VERSION 3.22)

project(homework_2)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_executable(homework_2
main.cpp
sql_query_builder.h
sql_query_builder.cpp
)

