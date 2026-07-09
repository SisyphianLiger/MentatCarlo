cmake_minimum_required(VERSION 4.2.0)

project(MentatCarlo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(MentatCarlo)

target_sources(MentatCarlo
    PRIVATE
    src/main.cpp
)
