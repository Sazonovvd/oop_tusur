cmake_minimum_required(VERSION 3.16)
project(2048Game LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(2048Game
    main.cpp
    mainwindow.cpp
    game.cpp
)

target_link_libraries(2048Game PRIVATE Qt6::Widgets)