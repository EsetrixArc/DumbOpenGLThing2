#pragma once

#include <glad/gl.h>
#include <string>
#include <fstream>

GLuint compileShader(const std::string& path, GLenum shaderType);
GLuint createShaderProgram(const std::string& vertPath, const std::string& fragPath);
