cmake_minimum_required(VERSION 3.21)

project(CYBERTRACE VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(CYBERTRACE
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.h
)

target_link_libraries(CYBERTRACE PRIVATE Qt6::Widgets)

set_target_properties(CYBERTRACE PROPERTIES
    WIN32_EXECUTABLE TRUE
)
