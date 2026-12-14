cmake_minimum_required(VERSION 3.20)
project(calculadora LANGUAGES CXX)
add_executable(calculadora main.cpp)
target_compile_features(calculadora PRIVATE cxx_std_20)
