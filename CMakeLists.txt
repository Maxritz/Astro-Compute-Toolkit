cmake_minimum_required(VERSION 3.16)
project(AstroComputeToolkit VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Python bindings (optional)
option(BUILD_PYTHON "Build python bindings" ON)
if(BUILD_PYTHON)
    find_package(pybind11 CONFIG REQUIRED)
    add_subdirectory(python)
endif()

add_subdirectory(src)
