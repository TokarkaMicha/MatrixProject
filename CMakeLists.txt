cmake_minimum_required(VERSION 3.16)

project(MatrixProject LANGUAGES CXX)

add_executable(MatrixProject
    main.cpp
    matrix.h
    matrix_methods.cpp
    matrix_operators.cpp
)

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/macierz30.txt"
    "${CMAKE_CURRENT_BINARY_DIR}/macierz30.txt"
    COPYONLY
)

set_target_properties(MatrixProject PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)
