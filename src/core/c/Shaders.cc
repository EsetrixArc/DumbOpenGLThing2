#include "../Shaders.h"
#include "../Logger.h"
#include <stdexcept>
#include <format>

GLuint compileShader(const std::string& path, GLenum type) {
    std::ifstream file(path);
    if (!file)
        throw std::runtime_error("Could not open shader: " + path + "\n");

    std::string src((std::istreambuf_iterator<char>(file)),
                     std::istreambuf_iterator<char>());

    GLuint handle = glCreateShader(type);
    const char* p = src.c_str();
    glShaderSource(handle, 1, &p, nullptr);
    glCompileShader(handle);

    GLint ok;
    glGetShaderiv(handle, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetShaderInfoLog(handle, sizeof(log), nullptr, log);
        glDeleteShader(handle);
        throw std::runtime_error(std::format("Shader compile failed ({}):\n{}", path, log));
    }
    return handle;
}

GLuint createShaderProgram(const std::string& vertPath, const std::string& fragPath) {
    GLuint vs = compileShader(vertPath,  GL_VERTEX_SHADER);
    GLuint fs = compileShader(fragPath, GL_FRAGMENT_SHADER);

    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);

    GLint ok;
    glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetProgramInfoLog(prog, sizeof(log), nullptr, log);
        throw std::runtime_error(std::format("Shader link failed:\n{}", log));
    }

    glDeleteShader(vs);
    glDeleteShader(fs);
    return prog;
}
