cmake_minimum_required(VERSION 3.21)
project(GemCrush LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(GEMCRUSH_BUILD_GUI "Build the Qt Widgets application" ON)
option(GEMCRUSH_BUILD_GUI_EXAMPLE "Build the playable GUI integration example" OFF)

configure_file(data/levels.txt data/levels.txt COPYONLY)

add_library(GemCrushCore STATIC
    core/Board.cpp
    core/Board.h
    core/Match.cpp
    core/Match.h
    core/Eliminate.cpp
    core/Eliminate.h
    core/Game.cpp
    core/Game.h
    core/DataStructure.h
    core/GameType.h
)
target_include_directories(GemCrushCore PUBLIC core)

add_executable(GemCrushConsole console/main.cpp)
target_link_libraries(GemCrushConsole PRIVATE GemCrushCore)

if(GEMCRUSH_BUILD_GUI OR GEMCRUSH_BUILD_GUI_EXAMPLE)
    find_package(Qt6 REQUIRED COMPONENTS Widgets Multimedia)
    set(gui_sources
        gui/Theme.h gui/SoundManager.h gui/SoundManager.cpp gui/audio.qrc
        gui/MainWindow.h gui/MainWindow.cpp
        gui/BoardWidget.h gui/BoardWidget.cpp
        gui/GemRenderer.h gui/GemRenderer.cpp
        gui/EliminationRenderer.h gui/EliminationRenderer.cpp
    )
endif()

if(GEMCRUSH_BUILD_GUI)
    qt_add_executable(GemCrushGui WIN32
        gui/main.cpp
        controller/GameController.h controller/GameController.cpp
        ${gui_sources})
    set_target_properties(GemCrushGui PROPERTIES AUTOMOC ON AUTORCC ON)
    target_include_directories(GemCrushGui PRIVATE controller gui)
    target_link_libraries(GemCrushGui PRIVATE GemCrushCore Qt6::Widgets Qt6::Multimedia)
    add_custom_command(TARGET GemCrushGui POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:GemCrushGui>/data"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/data/levels.txt"
            "$<TARGET_FILE_DIR:GemCrushGui>/data/levels.txt"
        VERBATIM)

    add_executable(GemCrushGuiSmoke
        controller/controller_smoke.cpp
        controller/GameController.h controller/GameController.cpp
        ${gui_sources})
    set_target_properties(GemCrushGuiSmoke PROPERTIES AUTOMOC ON AUTORCC ON)
    target_include_directories(GemCrushGuiSmoke PRIVATE controller gui)
    target_link_libraries(GemCrushGuiSmoke PRIVATE GemCrushCore Qt6::Widgets Qt6::Multimedia)
    add_custom_command(TARGET GemCrushGuiSmoke POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:GemCrushGuiSmoke>/data"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/data/levels.txt"
            "$<TARGET_FILE_DIR:GemCrushGuiSmoke>/data/levels.txt"
        VERBATIM)
endif()

if(GEMCRUSH_BUILD_GUI_EXAMPLE)
    qt_add_executable(GuiIntegrationExample WIN32 examples/GuiIntegrationExample.cpp ${gui_sources})
    set_target_properties(GuiIntegrationExample PROPERTIES AUTOMOC ON AUTORCC ON)
    target_include_directories(GuiIntegrationExample PRIVATE gui)
    target_link_libraries(GuiIntegrationExample PRIVATE GemCrushCore Qt6::Widgets Qt6::Multimedia)
    add_custom_command(TARGET GuiIntegrationExample POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:GuiIntegrationExample>/data"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/data/levels.txt"
            "$<TARGET_FILE_DIR:GuiIntegrationExample>/data/levels.txt"
        VERBATIM)
endif()
