cmake_minimum_required(VERSION 3.21)
project(StoryboardStudio VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Sql)

add_executable(StoryboardStudio
    src/main.cpp
    src/core/Database.cpp
    src/core/DocumentManager.cpp
    src/render/StrokeRenderer.cpp
    src/render/PanelCanvas.cpp
    src/ui/PanelGrid.cpp
    src/ui/MainWindow.cpp
)
target_include_directories(StoryboardStudio PRIVATE src)
target_link_libraries(StoryboardStudio PRIVATE
    Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Sql)

add_custom_command(TARGET StoryboardStudio POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/resources $<TARGET_FILE_DIR:StoryboardStudio>/resources)
