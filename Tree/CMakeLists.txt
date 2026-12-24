cmake_minimum_required(VERSION 2.8.11...3.30)

project(Tree VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


#set(PROJECT_SOURCES
#        main.cpp
#)

add_executable(${PROJECT_NAME} main.cpp Tree.h Tree.cpp)
