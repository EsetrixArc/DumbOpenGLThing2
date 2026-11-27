
#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <Camera.h>
#include <Logger.h>
#include <Shaders.h>
#include <Window.h>
#include <Physics.h>
#include <Skybox.h>
#include <Editor.h>
#include <Model/MeshUtils.h>
#include <Renderer/Renderer.h>
#include <globals.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <format>
#include <iostream>
#include <map>

float deltaTime = 0.f;

static const float JUMP_SPEED = 7.f;

void processInput(Window& window) {
    if (Camera.editorMode) return;

    float vel = Camera.MoveSpeed * deltaTime;

    // Flat front: horizontal movement regardless of pitch
    glm::vec3 flatFront = glm::vec3(Camera.Front.x, 0.f, Camera.Front.z);
    if (glm::length(flatFront) > 0.001f)
        flatFront = glm::normalize(flatFront);

    glm::vec3 movement(0.f);
    if (window.getKeyPressed(GLFW_KEY_W)) movement += flatFront;
    if (window.getKeyPressed(GLFW_KEY_S)) movement -= flatFront;
    if (window.getKeyPressed(GLFW_KEY_A)) movement -= Camera.Right();
    if (window.getKeyPressed(GLFW_KEY_D)) movement += Camera.Right();
    if (glm::length(movement) > 0.f)
        Camera.pos += glm::normalize(movement) * vel;

    if (window.getKeyPressed(GLFW_KEY_SPACE) && Camera.onGround)
        Camera.velY = JUMP_SPEED;
}

int run() {
    Logger logger("GAME");
    std::map<std::string, Mesh>   Meshes;

    Window window(1280, 720, "Horizon");
    if (window.getError() != 0) return 1;

    logger.Debug("Shaders:\n");
    GLuint shaderProgram, depthProgram;

    logger.Debug("  ~ shad.vert & shad.frag\n");
    try {
        shaderProgram = createShaderProgram(
            "assets/shaders/shad.vert",
            "assets/shaders/shad.frag");
    } catch (std::exception& e) {
        logger.Error(std::format("  {}\n", e.what()));
        logger.Error("Exiting.\n");
        return 1;
    }

    logger.Debug("  ~ depth.vert & depth.frag\n");
    try {
        depthProgram = createShaderProgram(
            "assets/shaders/depth.vert",
            "assets/shaders/depth.frag");
    } catch (std::exception& e) {
        logger.Error(std::format("  {}\n", e.what()));
        logger.Error("Exiting.\n");
        return 1;
    }

    logger.Debug("  ~ sky.vert & sky.frag\n");
    Skybox skybox;
    try {
        skybox = createSkybox(
            "assets/shaders/sky.vert",
            "assets/shaders/sky.frag");
    } catch (std::exception& e) {
        logger.Error(std::format("  {}\n", e.what()));
        logger.Error("Exiting.\n");
        return 1;
    }

    logger.Debug("Creating meshes...\n");

    // Build a cube mesh with uniform color across all faces
    std::vector<Vertex> verts;
    std::vector<GLuint> idx;

    auto face = [&](glm::vec3 n, glm::vec3 u, glm::vec3 v, glm::vec3 col) {
        static const int c[4][2] = {{-1,-1},{1,-1},{1,1},{-1,1}};
        GLuint base = (GLuint)verts.size();
        for (auto& k : c)
            verts.push_back({ (n + u*(float)k[0] + v*(float)k[1]) * 0.5f, col, n });
        idx.insert(idx.end(), {base, base+1, base+2, base+2, base+3, base});
    };

    auto makeCube = [&](glm::vec3 col) -> Mesh {
        verts.clear(); idx.clear();
        face({ 1,0,0}, {0,1,0}, {0,0,1}, col);
        face({-1,0,0}, {0,0,1}, {0,1,0}, col);
        face({0, 1,0}, {0,0,1}, {1,0,0}, col);
        face({0,-1,0}, {1,0,0}, {0,0,1}, col);
        face({0,0, 1}, {1,0,0}, {0,1,0}, col);
        face({0,0,-1}, {0,1,0}, {1,0,0}, col);
        return createMesh(verts, idx);
    };

    // Ground plane (flat quad at y = 0)
    Meshes["ground"] = createMesh({
        {{-0.5f, 0.f, -0.5f}, {0.30f, 0.55f, 0.25f}, {0,1,0}},
        {{ 0.5f, 0.f, -0.5f}, {0.30f, 0.55f, 0.25f}, {0,1,0}},
        {{ 0.5f, 0.f,  0.5f}, {0.28f, 0.52f, 0.23f}, {0,1,0}},
        {{-0.5f, 0.f,  0.5f}, {0.28f, 0.52f, 0.23f}, {0,1,0}},
    }, { 0,3,2, 2,1,0 });

    Meshes["building"]  = makeCube({0.50f, 0.50f, 0.55f});
    Meshes["darkbuild"] = makeCube({0.35f, 0.35f, 0.40f});
    Meshes["crate"]     = makeCube({0.60f, 0.45f, 0.30f});
    Meshes["pillar"]    = makeCube({0.55f, 0.55f, 0.60f});
    Meshes["accent"]    = makeCube({0.45f, 0.38f, 0.55f});

    // Ground: scale (100, 1, 100), positioned at origin
    Objects["ground"] = { &Meshes.at("ground"), glm::vec3(0), glm::vec3(100, 1, 100), glm::vec3(0) };

    // --- Buildings cluster (northeast) ---
    // Cube mesh is centered at origin (-0.5..0.5), so pos.y = scale.y/2 to sit on ground
    Objects["bld0"] = { &Meshes.at("building"),  glm::vec3( 12,  3.f, -18), glm::vec3(6,  6, 6),  glm::vec3(0) };
    Objects["bld1"] = { &Meshes.at("darkbuild"), glm::vec3( -8,  2.f, -14), glm::vec3(4,  4, 5),  glm::vec3(0) };
    Objects["bld2"] = { &Meshes.at("building"),  glm::vec3( 20,  4.f,  -5), glm::vec3(5,  8, 5),  glm::vec3(0) };
    Objects["bld3"] = { &Meshes.at("darkbuild"), glm::vec3(-18, 2.5f,  -8), glm::vec3(5,  5, 4),  glm::vec3(0) };
    Objects["bld4"] = { &Meshes.at("building"),  glm::vec3(  5, 1.5f,  15), glm::vec3(5,  3, 8),  glm::vec3(0) };
    Objects["bld5"] = { &Meshes.at("accent"),    glm::vec3(-12, 3.5f, -20), glm::vec3(4,  7, 4),  glm::vec3(0) };

    // --- Crate stacks ---
    Objects["cr0"]  = { &Meshes.at("crate"), glm::vec3( 4.0f, 0.5f,  5.0f), glm::vec3(1,   1, 1),   glm::vec3(0) };
    Objects["cr1"]  = { &Meshes.at("crate"), glm::vec3( 5.0f, 0.5f,  5.0f), glm::vec3(1,   1, 1),   glm::vec3(0) };
    Objects["cr2"]  = { &Meshes.at("crate"), glm::vec3( 4.5f, 1.5f,  5.0f), glm::vec3(1,   1, 1),   glm::vec3(0) };
    Objects["cr3"]  = { &Meshes.at("crate"), glm::vec3(-6.0f, 0.5f,  9.0f), glm::vec3(1.5f, 1, 1.5f), glm::vec3(0) };
    Objects["cr4"]  = { &Meshes.at("crate"), glm::vec3( 2.0f, 0.5f, -7.0f), glm::vec3(1,   1, 1),   glm::vec3(0) };
    Objects["cr5"]  = { &Meshes.at("crate"), glm::vec3( 2.0f, 1.5f, -7.0f), glm::vec3(1,   1, 1),   glm::vec3(0) };

    // --- Stone pillars (archway-ish) ---
    Objects["pl0"]  = { &Meshes.at("pillar"), glm::vec3(-1.0f, 2.f, -10.f), glm::vec3(1, 4, 1), glm::vec3(0) };
    Objects["pl1"]  = { &Meshes.at("pillar"), glm::vec3( 3.0f, 2.f, -10.f), glm::vec3(1, 4, 1), glm::vec3(0) };
    Objects["pl2"]  = { &Meshes.at("pillar"), glm::vec3(-8.0f, 1.5f,  2.f), glm::vec3(1, 3, 1), glm::vec3(0) };

    Camera.pos   = glm::vec3(0.f, 1.8f, 8.f);
    Camera.Front = glm::normalize(glm::vec3(0.f, -0.05f, -1.f));

    // ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window.getHandle(), true);
    ImGui_ImplOpenGL3_Init("#version 460");

    {
        ImGuiStyle& s = ImGui::GetStyle();
        s.WindowRounding    = 8.f;
        s.FrameRounding     = 5.f;
        s.GrabRounding      = 5.f;
        s.PopupRounding     = 5.f;
        s.ScrollbarRounding = 5.f;
        s.WindowPadding     = ImVec2(14, 12);
        s.FramePadding      = ImVec2(8,  4);
        s.ItemSpacing       = ImVec2(8,  6);
        s.WindowBorderSize  = 1.f;
        s.FrameBorderSize   = 0.f;
        s.ScrollbarSize     = 10.f;
        s.GrabMinSize       = 8.f;
        s.SeparatorTextBorderSize = 1.f;

        ImVec4* c = s.Colors;
        c[ImGuiCol_Text]             = ImVec4(0.90f, 0.91f, 0.95f, 1.00f);
        c[ImGuiCol_TextDisabled]     = ImVec4(0.42f, 0.44f, 0.52f, 1.00f);
        c[ImGuiCol_WindowBg]         = ImVec4(0.09f, 0.10f, 0.14f, 0.94f);
        c[ImGuiCol_ChildBg]          = ImVec4(0.07f, 0.08f, 0.11f, 1.00f);
        c[ImGuiCol_PopupBg]          = ImVec4(0.09f, 0.10f, 0.14f, 0.96f);
        c[ImGuiCol_Border]           = ImVec4(0.26f, 0.28f, 0.38f, 0.55f);
        c[ImGuiCol_FrameBg]          = ImVec4(0.14f, 0.15f, 0.21f, 1.00f);
        c[ImGuiCol_FrameBgHovered]   = ImVec4(0.20f, 0.22f, 0.31f, 1.00f);
        c[ImGuiCol_FrameBgActive]    = ImVec4(0.26f, 0.28f, 0.40f, 1.00f);
        c[ImGuiCol_TitleBg]          = ImVec4(0.07f, 0.08f, 0.11f, 1.00f);
        c[ImGuiCol_TitleBgActive]    = ImVec4(0.11f, 0.13f, 0.20f, 1.00f);
        c[ImGuiCol_ScrollbarBg]      = ImVec4(0.09f, 0.10f, 0.14f, 1.00f);
        c[ImGuiCol_ScrollbarGrab]    = ImVec4(0.28f, 0.30f, 0.42f, 1.00f);
        c[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.38f, 0.40f, 0.55f, 1.00f);
        c[ImGuiCol_ScrollbarGrabActive]  = ImVec4(0.48f, 0.50f, 0.68f, 1.00f);
        c[ImGuiCol_SliderGrab]       = ImVec4(0.48f, 0.54f, 0.80f, 1.00f);
        c[ImGuiCol_SliderGrabActive] = ImVec4(0.62f, 0.68f, 0.95f, 1.00f);
        c[ImGuiCol_Button]           = ImVec4(0.22f, 0.26f, 0.46f, 1.00f);
        c[ImGuiCol_ButtonHovered]    = ImVec4(0.32f, 0.38f, 0.62f, 1.00f);
        c[ImGuiCol_ButtonActive]     = ImVec4(0.18f, 0.22f, 0.38f, 1.00f);
        c[ImGuiCol_Header]           = ImVec4(0.22f, 0.26f, 0.46f, 0.65f);
        c[ImGuiCol_HeaderHovered]    = ImVec4(0.32f, 0.38f, 0.62f, 0.80f);
        c[ImGuiCol_HeaderActive]     = ImVec4(0.18f, 0.22f, 0.38f, 1.00f);
        c[ImGuiCol_Separator]        = ImVec4(0.26f, 0.28f, 0.38f, 0.60f);
        c[ImGuiCol_SeparatorHovered] = ImVec4(0.48f, 0.54f, 0.80f, 0.80f);
        c[ImGuiCol_SeparatorActive]  = ImVec4(0.62f, 0.68f, 0.95f, 1.00f);
        c[ImGuiCol_ResizeGrip]       = ImVec4(0.22f, 0.26f, 0.46f, 0.40f);
        c[ImGuiCol_ResizeGripHovered]= ImVec4(0.32f, 0.38f, 0.62f, 0.70f);
        c[ImGuiCol_ResizeGripActive] = ImVec4(0.48f, 0.54f, 0.80f, 1.00f);
        c[ImGuiCol_CheckMark]        = ImVec4(0.62f, 0.68f, 0.95f, 1.00f);
        c[ImGuiCol_Tab]              = ImVec4(0.14f, 0.15f, 0.22f, 1.00f);
        c[ImGuiCol_TabHovered]       = ImVec4(0.32f, 0.38f, 0.62f, 1.00f);
        c[ImGuiCol_TabSelected]      = ImVec4(0.22f, 0.26f, 0.46f, 1.00f);
    }

    logger.Debug("Starting main loop\n");
    float lastTime = 0.f;

    while (window.getError() == 0 && !window.shouldClose()) {
        float now  = (float)glfwGetTime();
        deltaTime  = now - lastTime;
        lastTime   = now;

        processInput(window);
        applyGravity(deltaTime);

        float aspect = (float)window.getWidth() / (float)window.getHeight();
        glm::mat4 view = glm::lookAt(Camera.pos, Camera.pos + Camera.Front, glm::vec3(0,1,0));
        glm::mat4 proj = glm::perspective(glm::radians(70.f), aspect, 0.1f, 500.f);

        // --- Shadow pass ---
        window.pass1();
        glUseProgram(depthProgram);
        glUniformMatrix4fv(glGetUniformLocation(depthProgram, "uLightSpace"), 1, GL_FALSE, glm::value_ptr(Camera.lightSpace));
        for (auto& o : Objects) render(depthProgram, o.second);

        // --- Main pass ---
        window.pass2();

        renderSkybox(skybox, view, proj, Camera.lightDir);

        glUseProgram(shaderProgram);
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "uViewProj"),  1, GL_FALSE, glm::value_ptr(proj * view));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "uLightSpace"), 1, GL_FALSE, glm::value_ptr(Camera.lightSpace));
        glUniform3fv(glGetUniformLocation(shaderProgram, "uLightDir"),  1, glm::value_ptr(Camera.lightDir));
        glUniform1i(glGetUniformLocation(shaderProgram, "uShadowMap"),  0);
        for (auto& o : Objects) render(shaderProgram, o.second);

        if (Camera.editorMode) {
            ImGui_ImplOpenGL3_NewFrame();
            ImGui_ImplGlfw_NewFrame();
            ImGui::NewFrame();

            renderEditor(Meshes);

            ImGui::Render();
            ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        }

        window.SwapBuffers();
        glfwPollEvents();
    }

    logger.Debug("Goodbye!\n");

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glDeleteProgram(shaderProgram);
    glDeleteProgram(depthProgram);
    destroySkybox(skybox);
    for (auto& m : Meshes) {
        glDeleteVertexArrays(1, &m.second.vao);
        glDeleteBuffers(1, &m.second.vbo);
        glDeleteBuffers(1, &m.second.ebo);
    }
    glfwTerminate();
    return 0;
}

int main() {
    try {
        return run();
    } catch (const std::exception& e) {
        std::cerr << "Fatal: " << e.what() << "\n";
        return 1;
    }
}
