cmake_minimum_required(VERSION 4.5)
project(snake)

set(CMAKE_CXX_STANDARD 20)

add_executable(snake
        main.cpp
        src/field.cpp
        src/field.hpp
        src/snake.cpp
        src/snake.hpp
        src/renderer.cpp
        src/renderer.hpp
        src/game.cpp
        src/game.hpp
        src/base-types.hpp
        src/bestscore.cpp
        src/bestscore.hpp)

find_package(raylib REQUIRED)
target_link_libraries(snake PRIVATE raylib)