cmake_minimum_required(VERSION 3.20)
project(256ss C)

set(CMAKE_C_STANDARD 11)

add_executable(256ss main.c structure.h structure.c)
