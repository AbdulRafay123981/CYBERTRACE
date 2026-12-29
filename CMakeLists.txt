cmake_minimum_required(VERSION 3.21)

project(CYBERTRACE VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_library(cybertrace_core
    src/core/graph.cpp
    src/core/securitytrace.cpp
    src/core/account_bst.cpp
    src/core/account_avl.cpp
    src/core/credential_table.cpp
)

target_include_directories(cybertrace_core PUBLIC src/core)

add_executable(cybertrace_tests
    tests/core_tests.cpp
)

target_link_libraries(cybertrace_tests PRIVATE cybertrace_core)

enable_testing()
add_test(NAME cybertrace_core_tests COMMAND cybertrace_tests)

qt_add_executable(CYBERTRACE
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.h
)

target_link_libraries(CYBERTRACE PRIVATE Qt6::Widgets cybertrace_core)

set_target_properties(CYBERTRACE PROPERTIES
    WIN32_EXECUTABLE TRUE
)
