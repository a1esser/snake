#include <iostream>

#include "raylib.h"
#include "src/snake.hpp"
#include "src/field.hpp"

int main() {
    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(670, 800, "Snake");
    SetTargetFPS(120);
    SetExitKey(KEY_NULL);

    {
        Snake snake;
        Field field;
        bool shouldExit = false;
        double fallTimer = 0;



    }
}
