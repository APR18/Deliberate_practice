cmake_minimum_required(VERSION 3.10)
project(ConsoleTetris)
add_executable(MyTetris main.cpp)
target_compile_definitions(MyTetris PRIVATE UNICODE _UNICODE)