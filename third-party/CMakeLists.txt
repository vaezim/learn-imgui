aux_source_directory(. SRC_LIST)

add_library(imgui ${SRC_LIST})
target_include_directories(imgui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
