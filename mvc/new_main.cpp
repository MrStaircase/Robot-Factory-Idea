#include "application.hpp"
#include "data/json_data.hpp"
#include "draw/sdl_draw.hpp"

int main(){
    JsonManager json_manager;
    SdlDrawManager sdl_draw_manager;
    SystemManager system_manager;

    JsonData json_data{json_manager};
    SdlDraw sdl_draw{sdl_draw_manager};

    Simulation simulation{system_manager};
    Application application{json_data, sdl_draw, simulation};

    application.run();

    return 0;
}
