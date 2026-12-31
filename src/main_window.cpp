#include "main_window.h"

#include <imgui.h>
#include <imgui_node_editor.h>

namespace ImGuiNode = ax::NodeEditor;


void ShowLearnImGuiFrame()
{
    static MainWindow mainWindow;
    mainWindow.Show();
}

void MainWindow::Show()
{
    constexpr ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_MenuBar;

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

void MainWindow::ShowLeftPanel()
{
    constexpr ImGuiChildFlags flags = ImGuiChildFlags_Borders;
    ImGui::BeginChild("LeftPanel", ImVec2(400, 0), flags);
    {

    }
    ImGui::EndChild();
}

void MainWindow::ShowRightPanel()
{
    constexpr ImGuiChildFlags flags = ImGuiChildFlags_Borders;
    ImGui::BeginChild("RightPanel", ImVec2(0, 0), flags);
    {
        ImGuiNode::Begin("ImGuiNode");
        {

        }
        ImGuiNode::End();
    }
    ImGui::EndChild();
}
