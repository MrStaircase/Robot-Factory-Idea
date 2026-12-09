#include "application.hpp"
#include "system/system_manager.hpp"
#include "json_data.hpp"
#include "sdl_draw.hpp"

#if EDIT_MODE
    #include "editor.hpp"
#endif

int main(){
    Simulation simulation;
    JsonData json_data;
    SdlDraw sdl_draw;

#if EDIT_MODE
    ImguiDraw imgui_draw{sdl_draw};
    Application application{json_data, imgui_draw, simulation};
#else
    Application application{json_data, sdl_draw, simulation};
#endif

    application.run();

    return 0;
}
