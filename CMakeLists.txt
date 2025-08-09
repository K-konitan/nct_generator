cmake_minimum_required(VERSION 3.2)
project(nct_generator CXX)

add_compile_options(-O2)

add_executable(${PROJECT_NAME}
    src/nct_generator.cpp
)

target_include_directories(${PROJECT_NAME}
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# target_link_libraries(${PROJECT_NAME}
# )