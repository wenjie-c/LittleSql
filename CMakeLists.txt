CMAKE_MINIMUM_REQUIRED(VERSION 3.10)
set(LANGUAGE CXX)
project(LittleSql VERSION 1.0)
set(CMAKE_CXX_STANDARD 14)


add_library(LittleSql LittleSql.hpp LittleSql.cpp sqlite3.h sqlite3.c)
set_target_properties(LittleSql PROPERTIES LINKER_LANGUAGE CXX)