
#include "../Editor.h"
#include <imgui.h>
#include <globals.h>
#include <glm/glm.hpp>
#include <format>

static void pushGreen() {
    ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0.18f, 0.46f, 0.28f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.24f, 0.60f, 0.36f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive,  ImVec4(0.14f, 0.36f, 0.22f, 1.00f));
}

static void pushRed() {
    ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0.50f, 0.16f, 0.16f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.70f, 0.22f, 0.22f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive,  ImVec4(0.38f, 0.12f, 0.12f, 1.00f));
}

void renderEditor(std::map<std::string, Mesh>& meshes) {
    static std::string selected;
    static char        newName[64] = "new_obj";
    static int         meshIdx     = 0;

    const char* meshNames[] = { "building", "darkbuild", "crate", "pillar", "accent" };

    ImGui::SetNextWindowSize(ImVec2(310, 560), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_FirstUseEver);
    ImGui::Begin("Scene Editor");

    ImGui::TextDisabled("Tab  to toggle  |  %zu objects", Objects.size());
    ImGui::Separator();
    ImGui::Spacing();

    // ── Object list ──────────────────────────────────────────────────────────
    ImGui::SeparatorText("Objects");

    if (ImGui::BeginListBox("##objects", ImVec2(-1, 170))) {
        for (auto& [name, obj] : Objects) {
            bool isSelected = (selected == name);

            if (isSelected)
                ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.28f, 0.36f, 0.62f, 1.00f));

            auto label = std::format("{}  ({:.1f}, {:.1f}, {:.1f})",
                                     name, obj.pos.x, obj.pos.y, obj.pos.z);
            if (ImGui::Selectable(label.c_str(), isSelected))
                selected = name;

            if (isSelected) {
                ImGui::SetItemDefaultFocus();
                ImGui::PopStyleColor();
            }
        }
        ImGui::EndListBox();
    }

    ImGui::Spacing();

    // ── Transform for selected object ────────────────────────────────────────
    if (!selected.empty() && Objects.count(selected)) {
        Object& obj = Objects[selected];

        ImGui::SeparatorText(selected.c_str());
        ImGui::Spacing();

        ImGui::BeginTable("##xform", 2, ImGuiTableFlags_None);
        ImGui::TableSetupColumn("lbl", ImGuiTableColumnFlags_WidthFixed, 44.f);
        ImGui::TableSetupColumn("ctl", ImGuiTableColumnFlags_WidthStretch);

        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::TextDisabled("Pos");
        ImGui::TableNextColumn();
        ImGui::SetNextItemWidth(-1);
        ImGui::DragFloat3("##pos", &obj.pos.x, 0.1f);

        ImGui::TableNextRow(); ImGui::TableNextColumn();
        ImGui::TextDisabled("Scale");
        ImGui::TableNextColumn();
        ImGui::SetNextItemWidth(-1);
        ImGui::DragFloat3("##scl", &obj.scale.x, 0.1f, 0.01f, 200.f);

        ImGui::EndTable();

        ImGui::Spacing();

        pushGreen();
        if (ImGui::Button("Snap to ground", ImVec2(-1, 0)))
            obj.pos.y = obj.scale.y * 0.5f;
        ImGui::PopStyleColor(3);

        ImGui::Spacing();

        pushRed();
        if (ImGui::Button("Delete", ImVec2(-1, 0))) {
            Objects.erase(selected);
            selected.clear();
        }
        ImGui::PopStyleColor(3);
    } else {
        ImGui::TextDisabled("Select an object above to edit it.");
    }

    ImGui::Spacing();

    // ── Spawn ─────────────────────────────────────────────────────────────────
    ImGui::SeparatorText("Spawn");
    ImGui::Spacing();

    ImGui::SetNextItemWidth(-1);
    ImGui::InputText("##name", newName, sizeof(newName));

    ImGui::SetNextItemWidth(-1);
    ImGui::Combo("##mesh", &meshIdx, meshNames, IM_ARRAYSIZE(meshNames));

    bool nameOk = newName[0] != '\0' && !Objects.count(newName);
    if (!nameOk) ImGui::BeginDisabled();
    pushGreen();
    if (ImGui::Button("Spawn", ImVec2(-1, 0)) && nameOk) {
        Objects[newName] = {
            &meshes.at(meshNames[meshIdx]),
            glm::vec3(0.f, 0.5f, 0.f),
            glm::vec3(1.f),
            glm::vec3(0.f)
        };
        selected = newName;
    }
    ImGui::PopStyleColor(3);
    if (!nameOk) ImGui::EndDisabled();

    if (!nameOk && newName[0] != '\0')
        ImGui::TextDisabled("Name already in use.");

    ImGui::End();
}
