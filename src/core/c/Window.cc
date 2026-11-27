#include "../Window.h"
#include <Camera.h>
#include <format>

const int ShadowResolution = 2048;
static GLuint shadowFBO, shadowTex;

namespace {
    void CursorCallback(GLFWwindow*, double xpos, double ypos) {
        // Always track position so there's no jump when leaving editor mode
        float diffX = (float)(xpos - Camera.MouseX);
        float diffY = (float)(Camera.MouseY - ypos);
        Camera.MouseX = xpos;
        Camera.MouseY = ypos;

        if (Camera.editorMode) return;

        Camera.yaw   += diffX * Camera.sensitivity;
        Camera.pitch += diffY * Camera.sensitivity;
        Camera.pitch  = glm::clamp(Camera.pitch, -89.f, 89.f);

        glm::vec3 front;
        front.x = cos(glm::radians(Camera.yaw)) * cos(glm::radians(Camera.pitch));
        front.y = sin(glm::radians(Camera.pitch));
        front.z = sin(glm::radians(Camera.yaw)) * cos(glm::radians(Camera.pitch));
        Camera.Front = front;
    }
    void FBCallback(GLFWwindow*, int w, int h) {
        glViewport(0, 0, w, h);
    }
}

Window::Window(int w, int h, const std::string& t) : logger("Window") {
    logger.Debug("Creating window...\n");

    if (!glfwInit()) {
        logger.Fatal("Failed to Init! {glfwInit}\n");
        error = 1; return;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(w, h, t.c_str(), nullptr, nullptr);
    width  = w;
    height = h;

    if (!window) {
        logger.Fatal("Failed to create Window! {glfwCreateWindow}\n");
        glfwTerminate();
        error = 1; return;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
        logger.Fatal("Failed to Init! {gladLoadGL}\n");
        error = 1; return;
    }

    logger.Debug(std::format("Renderer: {}\n",
        reinterpret_cast<const char*>(glGetString(GL_RENDERER))));
    logger.Debug(std::format("Version:  {}\n",
        reinterpret_cast<const char*>(glGetString(GL_VERSION))));

    glClearColor(0.f, 0.f, 0.f, 0.f);
    glEnable(GL_DEPTH_TEST);

    logger.Debug("Window Created.\n");
    logger.Debug("Assigning Callbacks.\n");

    glfwGetCursorPos(window, &Camera.MouseX, &Camera.MouseY);
    glfwSetCursorPosCallback(window, CursorCallback);
    glfwSetFramebufferSizeCallback(window, FBCallback);
    glfwSetKeyCallback(window,
        [](GLFWwindow* w, int key, int, int action, int) {
            if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
                glfwSetWindowShouldClose(w, GL_TRUE);
            if (key == GLFW_KEY_TAB && action == GLFW_PRESS) {
                Camera.editorMode = !Camera.editorMode;
                glfwSetInputMode(w, GLFW_CURSOR,
                    Camera.editorMode ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED);
            }
        }
    );
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // Shadow FBO
    glGenFramebuffers(1, &shadowFBO);
    glGenTextures(1, &shadowTex);
    glBindTexture(GL_TEXTURE_2D, shadowTex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24,
        ShadowResolution, ShadowResolution, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float border[] = {1,1,1,1};
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, border);

    glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, shadowTex, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Window::pass1() {
    glViewport(0, 0, ShadowResolution, ShadowResolution);
    glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO);
    glClear(GL_DEPTH_BUFFER_BIT);
}

void Window::pass2() {
    glfwGetFramebufferSize(window, &width, &height);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, width, height);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, shadowTex);
}
