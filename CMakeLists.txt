cmake_minimum_required(VERSION 3.20)
project(GameNameTBD LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)
add_subdirectory(vendored/json EXCLUDE_FROM_ALL)
add_subdirectory(vendored/entt EXCLUDE_FROM_ALL)
add_subdirectory(vendored/Catch2 EXCLUDE_FROM_ALL)

# game source files

set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/mvc")
set(TEST_DIR "${CMAKE_CURRENT_SOURCE_DIR}/tests")
set(APP_ENTRY_POINT "${SRC_DIR}/new_main.cpp")

file(GLOB_RECURSE GAME_CORE_SOURCES CONFIGURE_DEPENDS "${SRC_DIR}/*.cpp")
list(REMOVE_ITEM GAME_CORE_SOURCES "${APP_ENTRY_POINT}")

file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS "${TEST_DIR}/*.cpp")

add_library(game_core STATIC
    ${GAME_CORE_SOURCES}
)

target_link_libraries(game_core PUBLIC
    SDL3::SDL3
    EnTT::EnTT
    nlohmann_json::nlohmann_json
)

target_include_directories(game_core PUBLIC
    mvc
    vendored/imgui
    vendored/imgui/backends
)

add_library(imgui STATIC
    vendored/imgui/imgui.cpp
    vendored/imgui/imgui_draw.cpp
    vendored/imgui/imgui_tables.cpp
    vendored/imgui/imgui_widgets.cpp
    vendored/imgui/backends/imgui_impl_sdl3.cpp
    vendored/imgui/backends/imgui_impl_sdlrenderer3.cpp
)

target_link_libraries(imgui PRIVATE 
    SDL3::SDL3
)

target_include_directories(imgui PUBLIC
    vendored/imgui
    vendored/imgui/backends
)

add_executable(main WIN32 
    ${APP_ENTRY_POINT}
)

target_link_libraries(main PRIVATE
    game_core
    imgui
)

add_executable(edit WIN32
    ${APP_ENTRY_POINT}
)

target_compile_definitions(edit PRIVATE
    Editable=1
)

target_link_libraries(edit PRIVATE
    game_core
    imgui
)

include(CTest)

if(BUILD_TESTING)

    add_executable(unit_tests
        ${TEST_SOURCES}
    )

    target_link_libraries(unit_tests PRIVATE
        game_core
        Catch2::Catch2WithMain
    )

    include(Catch)
    catch_discover_tests(unit_tests)

endif()