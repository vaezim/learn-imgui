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
    // Popup window
    if (ImGui::BeginPopupContextWindow("PopupContextWindow")) {
      if (ImGui::MenuItem("Add Container")) {
        AddContainer();
      }
      ImGui::EndPopup();
    }

    // Containers list
    if (ImGui::CollapsingHeader("Containers", ImGuiTreeNodeFlags_DefaultOpen)) {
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
      // Show containers
      for (const auto &container : m_containers) {
        container.Show();
      }
    }
    ImGuiNode::End();
  }
  ImGui::EndChild();
}

void MainWindow::AddContainer() {
  auto name =
      std::string("Container") + std::to_string(m_containers.size() + 1);
  m_containers.emplace_back(
      name, randomFloat(0, MAX_CANVAS_SIZE), randomFloat(0, MAX_CANVAS_SIZE),
      randomFloat(MIN_CONTAINER_SIZE, MAX_CONTAINER_SIZE),
      randomFloat(MIN_CONTAINER_SIZE, MAX_CONTAINER_SIZE));
}

void Container::Show() const {
  auto drawList = ImGui::GetWindowDrawList();
  drawList->AddRectFilled(ImVec2(x, y), ImVec2(x + width, y + height),
                          CONTAINER_COLOR, CONTAINER_ROUNDING);
}

float randomFloat(float min, float max) {
  static std::random_device rd;
  static std::mt19937 gen(rd());
  std::uniform_real_distribution<float> dist(min, max);
  return dist(gen);
}
