cmake_minimum_required(VERSION 3.21)
project(GemCrush LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(GEMCRUSH_BUILD_GUI "Build the Qt Widgets application" ON)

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

if(GEMCRUSH_BUILD_GUI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    qt_add_executable(GemCrushGui WIN32
        gui/main.cpp gui/Theme.h
        gui/MainWindow.h gui/MainWindow.cpp
        gui/BoardWidget.h gui/BoardWidget.cpp
        gui/GemRenderer.h gui/GemRenderer.cpp
        gui/EliminationRenderer.h gui/EliminationRenderer.cpp
    )
    set_target_properties(GemCrushGui PROPERTIES AUTOMOC ON)
    target_link_libraries(GemCrushGui PRIVATE GemCrushCore Qt6::Widgets)
endif()
