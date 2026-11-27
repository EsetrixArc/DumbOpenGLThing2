cmake_minimum_required(VERSION 3.16)

project(GameApp LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3  CONFIG REQUIRED)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cc"
)

set(GLAD_SRC          "${CMAKE_SOURCE_DIR}/../Utils/glad/src/gl.c")
set(GLAD_INC          "${CMAKE_SOURCE_DIR}/../Utils/glad/include")
set(IMGUI_BACKENDS    "${CMAKE_SOURCE_DIR}/../Utils/imgui_backends")

add_executable(GameApp
    src/main.cpp
    ${GLAD_SRC}
    ${SOURCES}
    ${IMGUI_BACKENDS}/imgui_impl_glfw.cpp
    ${IMGUI_BACKENDS}/imgui_impl_opengl3.cpp
)

target_compile_options(GameApp PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

find_library(IMGUI_LIB imgui REQUIRED)

target_link_libraries(GameApp PRIVATE
    OpenGL
    glfw
    ${IMGUI_LIB}
)

target_include_directories(GameApp PRIVATE
    ${GLAD_INC}
    ${IMGUI_BACKENDS}
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core
)
