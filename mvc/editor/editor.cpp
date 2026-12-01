#include "editor.hpp"

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

ImguiDraw::ImguiDraw(SdlDraw& sdl_draw): _sdl_draw(sdl_draw){
    ImGui::CreateContext();

    ImGui::StyleColorsDark();

    if (!ImGui_ImplSDL3_InitForSDLRenderer(_sdl_draw.window(), _sdl_draw.renderer()))
        return;
        // return false;

    if (!ImGui_ImplSDLRenderer3_Init(_sdl_draw.renderer()))
        return;
        // return false;

    // return true;
}

ImguiDraw::~ImguiDraw(){
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();

    ImGui::DestroyContext();
}


void ImguiDraw::draw(const Registry& registry){
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    ImGui::Begin("Editor");

    //TODO: implement editor here
    
    ImGui::End();

    ImGui::Render();

    ImGui_ImplSDLRenderer3_RenderDrawData(
        ImGui::GetDrawData(),
        _sdl_draw.renderer()
    );
    
    _sdl_draw.draw(registry);
}

const std::vector<Event> ImguiDraw::get_events(){
    return _sdl_draw.get_events();
}