#include "raylib.h"
#include "src/snake.hpp"
#include "src/field.hpp"
#include "src/game.hpp"
#include "src/renderer.hpp"
#include "src/bestscore.hpp"
#include "src/background.h"

enum class State { Lobby, Playing };

int main() {
    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(900, 520, "Snake");
    SetTargetFPS(120);
    SetExitKey(KEY_NULL);

    // For Build on Windows
    Image img = { BACKGROUND_DATA, BACKGROUND_WIDTH, BACKGROUND_HEIGHT, 1, BACKGROUND_FORMAT };
    const Texture2D background = LoadTextureFromImage(img);

    // const Texture2D background = LoadTexture("../src/background.png");

    {
        Game game;
        Renderer renderer;
        State state = State::Lobby;
        bool shouldExit = false;
        const double tick = 0.15;
        double timer = 0;
        int bestScore = loadBestScore("../src/best.txt");
        int previousRecord = bestScore;

        while (!shouldExit && !WindowShouldClose()) {
            if (state == State::Lobby) {
                if (IsKeyPressed(KEY_ENTER)) {
                    previousRecord = bestScore;
                    game.restart();
                    timer = 0;
                    state = State::Playing;
                }
                if (IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_ESCAPE)) shouldExit = true;
            } else {
                if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) game.moveUp();
                if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) game.moveDown();
                if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) game.moveLeft();
                if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) game.moveRight();

                if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_P)) game.pause();

                if (IsKeyPressed(KEY_R)) {
                    updateBestScore(game, bestScore);
                    previousRecord = bestScore;
                    game.restart();
                    timer = 0;
                }
                if (IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_ESCAPE)) {
                    updateBestScore(game, bestScore);
                    state = State::Lobby;
                }

                if (!game.isPaused() && !game.isGameOver() && !game.isWin()) {
                    timer += GetFrameTime();
                    if (timer >= tick) {
                        game.update();
                        timer = 0;
                    }
                }

                if (game.isGameOver() || game.isWin()) {
                    updateBestScore(game, bestScore);
                }
                
            }

            BeginDrawing();
            ClearBackground(BLACK);
            DrawTexture(background, 0, 0, GRAY);

            if (state == State::Lobby) renderer.drawLobby(bestScore);
            else                       renderer.draw(game, previousRecord, game.getScore());
            EndDrawing();
        }
    }

    UnloadTexture(background);
    CloseWindow();
    return 0;
}
