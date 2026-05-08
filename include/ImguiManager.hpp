#pragma once
#include "imgui.h"
#include "imgui_internal.h"
#include "implot.h"
#include "Window.h"
#include "Audio/AudioChain/AudioMixer.h"
#include "backends/imgui_impl_opengl3.h"
#include "backends/imgui_impl_glfw.h"

struct DockspaceDescriptor {
    ImGuiID DockspaceID;
    ImGuiViewport* MainViewport;
};

namespace ImguiManager
{
    static void InitImgui(Window& window)
    {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
        io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;         // IF using Docking Branch

        // Setup Platform/Renderer backends
        ImGui_ImplGlfw_InitForOpenGL(window.GetWindow(), true);          // Second param install_callback=true will install GLFW callbacks and chain to existing ones.
        ImGui_ImplOpenGL3_Init();

        ImGui::CreateContext();
        ImPlot::CreateContext();
    }
    
    static DockspaceDescriptor InitDockspace() {
        
        ImGuiID dockspace_id = ImGui::GetID("My Dockspace");
        ImGuiViewport* viewport = ImGui::GetMainViewport();

        // Create settings
        if (ImGui::DockBuilderGetNode(dockspace_id) == nullptr)
        {
            ImGui::DockBuilderAddNode(dockspace_id, ImGuiDockNodeFlags_DockSpace);
            ImGui::DockBuilderSetNodeSize(dockspace_id, viewport->Size);
            ImGuiID dock_id_left = 0;
            ImGuiID dock_id_right = 0;
            ImGuiID dock_id_bottom = 0;
            ImGuiID dock_id_bottom_left = 0;
            ImGuiID dock_id_main = dockspace_id;
            ImGui::DockBuilderSplitNode(dock_id_main, ImGuiDir_Left, 0.15f, &dock_id_left, &dock_id_main);
            ImGui::DockBuilderSplitNode(dock_id_main, ImGuiDir_Down, 0.20f, &dock_id_bottom, &dock_id_main);
            ImGui::DockBuilderSplitNode(dock_id_left, ImGuiDir_Down, 0.20f, &dock_id_bottom_left, &dock_id_left);
            ImGui::DockBuilderSplitNode(dock_id_main, ImGuiDir_Right, 0.20f, &dock_id_right, &dock_id_main);

            ImGui::DockBuilderDockWindow("Playlist", dock_id_main);
            ImGui::DockBuilderDockWindow("Samples", dock_id_left);
            ImGui::DockBuilderDockWindow("Visualizer", dock_id_bottom_left);
            ImGui::DockBuilderDockWindow("Mixer", dock_id_bottom);

            ImGui::DockBuilderDockWindow("Effect Ch0", dock_id_right);

            for (int i = AudioMixer::SubmixChannelAmount; i > 0; i --) {
                ImGuiID dock_id_effect = 0;
                ImGui::DockBuilderSplitNode(dock_id_right, ImGuiDir_Down, 0.10f, &dock_id_effect, &dock_id_right);
                ImGui::DockBuilderDockWindow((std::string("Effect Ch") + std::to_string(i)).c_str(), dock_id_effect);
            }
            ImGui::DockBuilderFinish(dockspace_id);
        }
        
        return {dockspace_id, viewport};
        
    }

    static void BeginFrame()
    {
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
    }

    static void EndFrame()
    {
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    }

    static void UninitImgui()
    {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImPlot::DestroyContext();
        ImGui::DestroyContext();
    }
}
