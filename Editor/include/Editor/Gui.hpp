#pragma once

#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"

#include "Tin/Tin.hpp"

#include "IconsFontAwesome7.h"

namespace Gui {
    // For docking
    static bool showDockSpace = true;

    void SetupImGui(const Tin::Window& window);

    void MainDockSpace(bool* p_open);

    void NewFrame();

    void Render();

    void Shutdown();
}
