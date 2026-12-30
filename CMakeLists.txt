cmake_minimum_required(VERSION 3.20)
project(learn_imgui)

set(THIRD_PARTY_INCLUDE_DIR ${CMAKE_SOURCE_DIR}/third-party)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

add_subdirectory(third-party)
add_subdirectory(src)
