cmake_minimum_required(VERSION 3.28)

set(CMAKE_C_COMPILER clang)
set(CMAKE_CXX_COMPILER clang++)

project(GameNameTBD LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 23)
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
set(MODEL_DIR "${CMAKE_CURRENT_SOURCE_DIR}/model")
set(VIEW_DIR "${CMAKE_CURRENT_SOURCE_DIR}/view")
set(DATA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/data")
set(APP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/app")
set(EDITOR_DIR "${CMAKE_CURRENT_SOURCE_DIR}/editor")
set(TEST_DIR "${CMAKE_CURRENT_SOURCE_DIR}/tests")
set(APP_ENTRY_POINT "${APP_DIR}/main.cpp")

file(GLOB_RECURSE MODEL_SOURCES CONFIGURE_DEPENDS "${MODEL_DIR}/*.cpp")
file(GLOB_RECURSE MODEL_MODULES CONFIGURE_DEPENDS "${MODEL_DIR}/*.cppm")
file(GLOB_RECURSE VIEW_SOURCES CONFIGURE_DEPENDS "${VIEW_DIR}/*.cpp")
file(GLOB_RECURSE VIEW_MODULES CONFIGURE_DEPENDS "${VIEW_DIR}/*.cppm")
file(GLOB_RECURSE DATA_SOURCES CONFIGURE_DEPENDS "${DATA_DIR}/*.cpp")
file(GLOB_RECURSE DATA_MODULES CONFIGURE_DEPENDS "${DATA_DIR}/*.cppm")
file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS "${APP_DIR}/*.cpp")
file(GLOB_RECURSE APP_MODULES CONFIGURE_DEPENDS "${APP_DIR}/*.cppm")
list(REMOVE_ITEM APP_SOURCES "${APP_ENTRY_POINT}")
file(GLOB_RECURSE EDITOR_SOURCES CONFIGURE_DEPENDS "${EDITOR_DIR}/*.cpp")
file(GLOB_RECURSE EDITOR_MODULES CONFIGURE_DEPENDS "${EDITOR_DIR}/*.cppm")
file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS "${TEST_DIR}/*.cpp")
file(GLOB_RECURSE TEST_MODULES CONFIGURE_DEPENDS "${TEST_DIR}/*.cppm")


# --------Dear ImGui definition-------------
add_library(imgui STATIC
    vendored/imgui/imgui.cpp
    vendored/imgui/imgui_draw.cpp
    vendored/imgui/imgui_tables.cpp
    vendored/imgui/imgui_widgets.cpp
    vendored/imgui/backends/imgui_impl_sdl3.cpp
    vendored/imgui/backends/imgui_impl_sdlrenderer3.cpp
)
target_include_directories(imgui PUBLIC vendored/imgui vendored/imgui/backends)
target_link_libraries(imgui PRIVATE SDL3::SDL3)
# dear imgui is using SDL3
# --------Dear ImGui defintion end-----------

# model (logic)
add_library(game_model STATIC ${MODEL_SOURCES})
target_sources(game_model PUBLIC FILE_SET CXX_MODULES FILES ${MODEL_MODULES})
target_include_directories(game_model PUBLIC ${MODEL_DIR})
target_link_libraries(game_model PUBLIC EnTT::EnTT)

# data
add_library(game_data STATIC ${DATA_SOURCES})
target_sources(game_data PUBLIC FILE_SET CXX_MODULES FILES ${DATA_MODULES})
target_include_directories(game_data PUBLIC ${DATA_DIR})
target_link_libraries(game_data PUBLIC game_model nlohmann_json::nlohmann_json)

# view (draw, presentation)
add_library(game_view STATIC ${VIEW_SOURCES})
target_sources(game_view PUBLIC FILE_SET CXX_MODULES FILES ${VIEW_MODULES})
target_include_directories(game_view PUBLIC ${VIEW_DIR})
target_link_libraries(game_view PUBLIC game_model SDL3::SDL3)

# app (main loop)
# add_library(game_app STATIC ${APP_SOURCES})
# target_sources(game_app PUBLIC FILE_SET CXX_MODULES FILES ${APP_MODULES})
add_library(game_app INTERFACE)
target_include_directories(game_app INTERFACE ${APP_DIR})
target_link_libraries(game_app INTERFACE game_model game_data game_view)

# editor
add_library(game_editor STATIC ${EDITOR_SOURCES})
target_sources(game_editor PUBLIC FILE_SET CXX_MODULES FILES ${EDITOR_MODULES})
target_include_directories(game_editor PUBLIC ${EDITOR_DIR})
target_link_libraries(game_editor PUBLIC game_app imgui)

# executables
add_executable(main WIN32 ${APP_ENTRY_POINT})
target_link_libraries(main PRIVATE game_app)

add_executable(edit WIN32 ${APP_ENTRY_POINT})
target_compile_definitions(edit PRIVATE EDIT_MODE=1)
target_link_libraries(edit PRIVATE game_editor)

# tests
include(CTest)

if(BUILD_TESTING)

    add_executable(unit_tests
        ${TEST_SOURCES}
    )
    target_sources(unit_tests PUBLIC FILE_SET CXX_MODULES FILES ${TEST_MODULES})

    target_link_libraries(unit_tests PRIVATE
        game_model
        game_data
        Catch2::Catch2WithMain
    )

    include(Catch)
    catch_discover_tests(unit_tests)

endif()