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
        // Containers header
        bool containerHeaderOpen = ImGui::CollapsingHeader(
            "Containers", ImGuiTreeNodeFlags_DefaultOpen);

        // Popup context
        if (ImGui::BeginPopupContextItem("PopupContext")) {
            if (ImGui::MenuItem("Add container...")) {
                AddContainer();
            }
            if (ImGui::MenuItem("Clear")) {
                m_containers.clear();
            }
            ImGui::EndPopup();
        }

        // Containers
        if (containerHeaderOpen) {
            for (auto &[_, container] : m_containers) {
                if (ImGui::TreeNodeEx(container.name.c_str(),
                                      ImGuiTreeNodeFlags_DefaultOpen)) {

                    // Popup context
                    if (ImGui::BeginPopupContextItem("PopupContext")) {
                        if (ImGui::MenuItem("Add node...")) {
                            AddNode(container.id);
                        }
                        if (ImGui::MenuItem("Clear")) {
                            container.nodes.clear();
                        }
                        ImGui::EndPopup();
                    }

                    // Nodes
                    for (const auto &[_, node] : container.nodes) {
                        ImGui::TreeNodeEx(
                            node.name.c_str(),
                            ImGuiTreeNodeFlags_Leaf |
                                ImGuiTreeNodeFlags_NoTreePushOnOpen);
                    }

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
            for (const auto &[_, container] : m_containers) {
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

            // Nodes
            for (auto &[_, container] : m_containers) {
                for (auto &[_, node] : container.nodes) {
                    ImGuiNode::BeginNode(node.id);
                    {
                        ImGui::TextColored(ImColor(1.f, 1.f, 1.f), "%s",
                                           node.name.c_str());
                    }
                    ImGuiNode::EndNode();
                    if (node.needsPositioning) {
                        node.size = ImGuiNode::GetNodeSize(node.id);
                        node.Reposition();
                        node.needsPositioning = false;
                    }
                }
            }
        }
        ImGuiNode::End();
    }
    ImGui::EndChild();
}

void MainWindow::AddContainer() {
    int id = m_containers.size() + 1;
    m_containers.emplace(std::make_pair(
        id, Container(id, ImVec2(RandomFloat(0, MAX_CANVAS_SIZE),
                                 RandomFloat(0, MAX_CANVAS_SIZE)))));
}

void MainWindow::AddNode(int groupId) {
    int id = MakeNodeId(groupId, m_containers.at(groupId).nodes.size());
    m_containers.at(groupId).nodes.emplace(
        std::make_pair(id, Node(id, groupId)));
}

void Node::Reposition() {
    ImVec2 groupPos = ImGuiNode::GetNodePosition(groupId);
    ImVec2 groupSize = ImGuiNode::GetNodeSize(groupId);
    float minX = groupPos.x + GROUP_NODE_PADDING;
    float maxX = groupPos.x + groupSize.x - size.x - GROUP_NODE_PADDING;
    float minY = groupPos.y + GROUP_NODE_PADDING;
    float maxY = groupPos.y + groupSize.y - size.y - GROUP_NODE_PADDING;
    pos = ImVec2(RandomFloat(minX, maxX), RandomFloat(minY, maxY));
    ImGuiNode::SetNodePosition(id, pos);
}

int MakeNodeId(int groupId, int nodeIdx) { return (groupId << 10) + nodeIdx; }

float RandomFloat(float min, float max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(min, max);
    return dist(gen);
}
