cmake_minimum_required(VERSION 3.16)

project(AquaFarm
    VERSION 1.0.0
    DESCRIPTION "Smart irrigation manager: bores, farms, Warabandi scheduling and water blending"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Qt build helpers: moc for Q_OBJECT classes, rcc for resources, uic for .ui files
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Prefer Qt 6, fall back to Qt 5.15
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

option(BUILD_CONSOLE "Also build the original console version (AquaFarmConsole)" OFF)

# ---------------------------------------------------------------------------
# Core data structures (no Qt dependency)
#   BST (bores), circular list (Warabandi), max-heap (requests),
#   queue (bore distribution), stack (undo), sorting algorithms
# ---------------------------------------------------------------------------
add_library(aquacore STATIC
    Bore.cpp         Bore.h
    BoreTree.cpp     BoreTree.h
    BoreQueue.cpp    BoreQueue.h
    Farm.cpp         Farm.h
    FarmList.cpp     FarmList.h
    FarmHeap.cpp     FarmHeap.h
    UndoStack.cpp    UndoStack.h
    Sorting.cpp      Sorting.h
)
target_include_directories(aquacore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# ---------------------------------------------------------------------------
# Qt desktop application
# ---------------------------------------------------------------------------
set(AQUAFARM_GUI_SOURCES
    gui/main.cpp
    gui/MainWindow.cpp   gui/MainWindow.h
    gui/AquaEngine.cpp   gui/AquaEngine.h
    gui/Widgets.cpp      gui/Widgets.h
    gui/Theme.h
    gui/LabPage.h
    gui/Views.h
    gui/Illustrations.h
)

if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    qt_add_executable(AquaFarm ${AQUAFARM_GUI_SOURCES})
else()
    add_executable(AquaFarm ${AQUAFARM_GUI_SOURCES})
endif()

target_include_directories(AquaFarm PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/gui)
target_link_libraries(AquaFarm PRIVATE aquacore Qt${QT_VERSION_MAJOR}::Widgets)

set_target_properties(AquaFarm PROPERTIES
    WIN32_EXECUTABLE ON          # no console window on Windows
    MACOSX_BUNDLE ON
    MACOSX_BUNDLE_GUI_IDENTIFIER com.aquafarm.app
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION}
)

if(MSVC)
    target_compile_options(AquaFarm PRIVATE /W4 /utf-8)
    target_compile_options(aquacore PRIVATE /W3 /utf-8)
else()
    target_compile_options(AquaFarm PRIVATE -Wall -Wextra)
endif()

# ---------------------------------------------------------------------------
# Optional: original console program, kept for reference
# ---------------------------------------------------------------------------
if(BUILD_CONSOLE)
    add_executable(AquaFarmConsole console/main_console.cpp)
    target_link_libraries(AquaFarmConsole PRIVATE aquacore)
endif()

# ---------------------------------------------------------------------------
# Install (and, on Windows, copy the Qt runtime next to the .exe)
# ---------------------------------------------------------------------------
include(GNUInstallDirs)
install(TARGETS AquaFarm
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

if(WIN32 AND TARGET Qt${QT_VERSION_MAJOR}::qmake)
    get_target_property(_qmake_exe Qt${QT_VERSION_MAJOR}::qmake IMPORTED_LOCATION)
    get_filename_component(_qt_bin_dir "${_qmake_exe}" DIRECTORY)
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${_qt_bin_dir}")
    if(WINDEPLOYQT_EXECUTABLE)
        add_custom_command(TARGET AquaFarm POST_BUILD
            COMMAND "${WINDEPLOYQT_EXECUTABLE}" --no-translations "$<TARGET_FILE:AquaFarm>"
            COMMENT "Deploying Qt runtime with windeployqt")
    endif()
endif()
