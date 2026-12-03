#include "editor.hpp"

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

#include "system/pathfinder_system.hpp"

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
    
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr; // Disables both loading from and saving to imgui.ini
}

ImguiDraw::~ImguiDraw(){
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();

    ImGui::DestroyContext();
}

int x = 0;
int y = 0;

void ImguiDraw::draw(entt::registry& registry){
    _sdl_draw.render_scene(registry);

    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    ImGui::Begin("Editor");

    for (entt::entity e : registry.view<Transform>()){
        Transform& t = registry.get<Transform>(e);
        
        ImGui::SliderInt("x", &x, 0, 7);
        ImGui::SliderInt("y", &y, 0, 5);
        
        if (ImGui::Button("find path")){
            registry.emplace_or_replace<FindPath>(e, Vector2I{x, y});
        }
    }
    
    ImGui::End();

    ImGui::Render();

    ImGui_ImplSDLRenderer3_RenderDrawData(
        ImGui::GetDrawData(),
        _sdl_draw.renderer()
    );

    _sdl_draw.present();
}

const std::vector<Event> ImguiDraw::get_events(){
    const std::vector<SDL_Event> raw_events = _sdl_draw.get_raw_events();

    std::vector<Event> events;

    for(SDL_Event event: raw_events){
        if(event.type == SDL_EVENT_QUIT){
            events.emplace_back(EventType::QUIT);
        }
        else{
            events.emplace_back();
        }

        ImGui_ImplSDL3_ProcessEvent(&event);

        ImGuiIO& io = ImGui::GetIO();

        if (io.WantCaptureMouse)
            continue;
    }

    return events;
}