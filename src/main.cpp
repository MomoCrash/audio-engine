#include "pch.h"
#include <iostream>
#include <ostream>

#include "Window.h"

#define SEQUENTITY_IMPLEMENTATION
#include "Sequentity.h"

#include <glad/glad.h>

#include "ImguiManager.hpp"
#include "UI/MixerUI.h"
#include "UI/PlaylistUI.h"
#include "UI/SampleUI.h"
#include "implot.h"
#include "Audio/AudioEngine.h"
#include "Audio/Sound.h"
#include "Audio/SoundStream.h"
#include "UI/Visualizer.h"

int main(int argc, char *argv[])
{

    Window window("Noa", 1400, 800);

    ImguiManager::InitImgui(window);

    PlaylistUI  playlistUI;
    MixerUI     mixerUI(&playlistUI);
    SampleUI    sampleUI(&playlistUI);
    Visualizer  visualizer;

    ImGui::CreateContext();
    ImPlot::CreateContext();

    AudioEngine::Init();

    entt::registry& registry = playlistUI.GetRegistry();

    bool open = true;
    while (window.IsOpen())
    {

        AudioEngine::Update(playlistUI.GetPlaylistState().PlaylistTime);


        glClear(GL_COLOR_BUFFER_BIT);
        glfwPollEvents();

        ImguiManager::BeginFrame();

        DockspaceDescriptor dockspace = ImguiManager::InitDockspace();

        // Submit dockspace
        ImGui::DockSpaceOverViewport(dockspace.DockspaceID, dockspace.MainViewport, ImGuiDockNodeFlags_PassthruCentralNode);

        playlistUI.Update();

        mixerUI.Update();

        sampleUI.Update();

        playlistUI.Render();

        mixerUI.Render();

        sampleUI.Render();

        visualizer.Render();


        ImguiManager::EndFrame();
        glfwSwapBuffers(window.GetWindow());

    }
    ImguiManager::UninitImgui();
    AudioEngine::Uninit();
}
