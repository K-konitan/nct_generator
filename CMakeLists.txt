cmake_minimum_required(VERSION 3.2)
project(nct_generator CXX)

add_executable(${PROJECT_NAME}
    src/nct_generator.cpp
)

target_compile_options(${PROJECT_NAME}
    PUBLIC
    -std=c++11
    -Wall
    -O2
)

target_include_directories(${PROJECT_NAME}
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)