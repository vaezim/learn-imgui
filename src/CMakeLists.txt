aux_source_directory(. SRC_LIST)

find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(learn_imgui ${SRC_LIST})
target_include_directories(learn_imgui PRIVATE ${THIRD_PARTY_INCLUDE_DIR})
target_link_libraries(learn_imgui PRIVATE imgui glfw OpenGL::GL)
