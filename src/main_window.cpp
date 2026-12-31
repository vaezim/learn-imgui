#include "main_window.h"

#include <imgui.h>
#include <imgui_node_editor.h>
#include <random>

namespace ImGuiNode = ax::NodeEditor;

void ShowLearnImGuiFrame() {
    static MainWindow mainWindow;
    mainWindow.Show();
}

void MainWindow::Show() {
    constexpr ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration |
                                       ImGuiWindowFlags_NoMove |
                                       ImGuiWindowFlags_MenuBar;

    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->Pos);
    ImGui::SetNextWindowSize(ImGui::GetMainViewport()->Size);
    ImGui::Begin("MainWindow", nullptr, flags);
    {
        ShowLeftPanel();
        ImGui::SameLine();
        ShowRightPanel();
    }
    ImGui::End();
}

void MainWindow::ShowLeftPanel() {
    constexpr ImGuiChildFlags flags = ImGuiChildFlags_Borders;
    ImGui::BeginChild("LeftPanel", ImVec2(400, 0), flags);
    {
        // Popup menu
        if (ImGui::BeginPopupContextWindow("PopupContext")) {
            if (ImGui::MenuItem("Add Container...")) {
                AddContainer();
            }
            ImGui::EndPopup();
        }

        // Containers header
        if (ImGui::CollapsingHeader("Containers",
                                    ImGuiTreeNodeFlags_DefaultOpen)) {
            for (const auto &container : m_containers) {
                if (ImGui::TreeNodeEx(container.name.c_str(),
                                      ImGuiTreeNodeFlags_DefaultOpen)) {
                    ImGui::TreePop();
                }
            }
        }
    }
    ImGui::EndChild();
}

void MainWindow::ShowRightPanel() {
    constexpr ImGuiChildFlags flags = ImGuiChildFlags_Borders;
    ImGui::BeginChild("RightPanel", ImVec2(0, 0), flags);
    {
        ImGuiNode::Begin("ImGuiNode");
        {
            // Group containers
            ImGuiNode::PushStyleColor(ImGuiNode::StyleColor_GroupBg,
                                      ImColor(0, 0, 100, 50));
            for (const auto &container : m_containers) {
                if (container.isFirstFrame) {
                    ImGuiNode::SetNodePosition(container.id, container.pos);
                    container.isFirstFrame = false;
                }
                ImGuiNode::BeginNode(container.id);
                {
                    ImGui::TextColored(ImColor(1.f, 1.f, 1.f), "%s",
                                       container.name.c_str());
                    ImGuiNode::Group(ImVec2(CONTAINER_WIDTH, CONTAINER_HEIGHT));
                }
                ImGuiNode::EndNode();
            }
            ImGuiNode::PopStyleColor();
        }
        ImGuiNode::End();
    }
    ImGui::EndChild();
}

void MainWindow::AddContainer() {
    int id = m_containers.size() + 1;
    std::string name = std::string("Container ") + std::to_string(id);
    m_containers.emplace_back(id, name,
                              ImVec2(randomFloat(0, MAX_CANVAS_SIZE),
                                     randomFloat(0, MAX_CANVAS_SIZE)));
}

float randomFloat(float min, float max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(min, max);
    return dist(gen);
}
