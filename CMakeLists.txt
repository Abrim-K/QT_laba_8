cmake_minimum_required(VERSION 3.16)

project(AnimationDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(AnimationDemo
    main.cpp
    mainwindow.cpp
    mainwindow.h
    spinner.cpp
    spinner.h
    overlays.cpp
    overlays.h
)

target_link_libraries(AnimationDemo PRIVATE Qt6::Widgets)
