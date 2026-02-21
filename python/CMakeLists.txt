cmake_minimum_required(VERSION 3.16)

pybind11_add_module(astro_compute astropy_bindings.cpp)

target_include_directories(astro_compute PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(astro_compute PRIVATE astro_compute)
