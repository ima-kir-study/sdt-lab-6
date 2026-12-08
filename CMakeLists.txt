cmake_minimum_required(VERSION 3.24)

project(
    app
    DESCRIPTION "Software Development Tools Lab 6"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(lib)
add_subdirectory(bin)

# enable_testing()
# add_subdirectory(tests)

