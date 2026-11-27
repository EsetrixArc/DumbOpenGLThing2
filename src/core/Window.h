#pragma once

#include <string>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include "Logger.h"

class Window {
    GLFWwindow* window;
    int width, height;
    Logger logger;
    int error = 0;
public:
    Window(int w, int h, const std::string& title);
    int        getError()      { return error; }
    int        getWidth()      { return width; }
    int        getHeight()     { return height; }
    glm::vec2  getWindowSize() { return glm::vec2(width, height); }
    void       SwapBuffers()   { glfwSwapBuffers(window); }
    bool       shouldClose()   { return glfwWindowShouldClose(window); }
    bool          getKeyPressed(int key) { return glfwGetKey(window, key); }
    GLFWwindow*   getHandle()            { return window; }
    void pass1();
    void pass2();
};
