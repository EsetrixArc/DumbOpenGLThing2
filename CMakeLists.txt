cmake_minimum_required(VERSION 3.16)

project(GameApp LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3  CONFIG REQUIRED)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cc"
)

set(GLAD_SRC "${CMAKE_SOURCE_DIR}/../Utils/glad/src/gl.c")
set(GLAD_INC "${CMAKE_SOURCE_DIR}/../Utils/glad/include")

add_executable(GameApp
    src/main.cpp
    ${GLAD_SRC}
    ${SOURCES}
)

target_compile_options(GameApp PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

target_link_libraries(GameApp PRIVATE
    OpenGL
    glfw
)

target_include_directories(GameApp PRIVATE
    ${GLAD_INC}
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core
)
