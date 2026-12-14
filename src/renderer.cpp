#include "raylib.h"

#include "renderer.hpp"

#include "field.hpp"
#include "game.hpp"
#include "snake.hpp"

const int hide_side = 1;

void Renderer::draw(const Game& game, int curRec, int newRec) {
    drawField(game.getField());
    drawSnake(game.getSnake());
    drawInfo(game, curRec, newRec);
}

void Renderer::drawLobby(int bestScore) {
    int centerX = GetScreenWidth() / 2;
    int centerY = GetScreenHeight() / 2;

    int maxWidth = MeasureText("Enter - Play", 40);
    int paddingX = 30;
    int paddingY = 20;

    Rectangle menuBox = {
        (GetScreenWidth() - maxWidth) / 2.0f - paddingX,
        (float)centerY - paddingY - 30,
        (float)maxWidth + paddingX * 2,
        90.0f + paddingY * 2
    };
    DrawRectangleRec(menuBox, Fade(BLACK, 0.7f));
    DrawRectangleLinesEx(menuBox, 2.0f, GRAY);

    const char* letters[] = {"S", "N", "A", "K", "E"};
    Color colors[] = {RED, ORANGE, YELLOW, GREEN, PURPLE};

    int totalWidth = MeasureText("SNAKE", 80);
    int currentX = (GetScreenWidth() - totalWidth) / 2;

    for (int i = 0; i < 5; i++) {
        DrawText(letters[i], currentX, centerY - 130, 80, colors[i]);
        currentX += MeasureText(letters[i], 80) + 80 / 10;
    }

    const char* record = TextFormat("Record: %d", bestScore);
    const char* play = "Play - Enter";
    const char* exit = "Exit - Q";

    DrawText(play, centerX - MeasureText(play, 40) / 2, centerY - 30, 40, GREEN);
    DrawText(exit, centerX - MeasureText(exit, 40) / 2, centerY + 20, 40, RED);
    DrawText(record, centerX - MeasureText(record, 30) / 2, centerY + 90, 30, GOLD);
}

//------------------------------------------------------------

void Renderer::drawField(const Field& field) {
    int fieldW = (field.getWidth() - 2 * hide_side) * scale;
    int fieldH = (field.getHeight() - 2 * hide_side) * scale;

    DrawRectangle(mv_x, mv_y, fieldW, fieldH, Fade(BLACK, 0.7f));

    for (int i = hide_side; i < field.getHeight() - hide_side; i++) {
        for (int j = hide_side; j < field.getWidth() - hide_side; j++) {
            int x = mv_x + (j - hide_side) * scale;
            int y = mv_y + (i - hide_side) * scale;

            if (field.getCell(i, j) == 2) {
                DrawCircle(x + scale / 2, y + scale / 2, scale / 2 - 3, RED);
            }
            DrawRectangleLines(x, y, scale, scale, GRAY);
        }
    }
}

void Renderer::drawSnake(const Snake& snake) {
    for (int i = hide_side; i < field_height - hide_side; i++) {
        for (int j = hide_side; j < field_width - hide_side; j++) {
            if (snake.occupies(j, i)) {
                DrawRectangle(mv_x + (j - hide_side) * scale + 1,
                              mv_y + (i - hide_side) * scale + 1,
                             scale - 2, scale - 2, GREEN);
            }
        }
    }
    Point head = snake.getPos();
    if (head.x >= hide_side && head.x < field_width - hide_side &&
        head.y >= hide_side && head.y < field_height - hide_side) {
        DrawRectangle(mv_x + (head.x - hide_side) * scale + 1,
                      mv_y + (head.y - hide_side) * scale + 1,
                     scale - 2, scale - 2, LIME);
    }

}

void Renderer::drawInfo(const Game& game, int curRec, int newRec) {
    int fieldW = (field_width - 2 * hide_side) * scale;
    int fieldH = (field_height - 2 * hide_side) * scale;
    int centerX = mv_x + fieldW / 2;
    int centerY = mv_y + fieldH / 2;

    const int x = 2 * mv_x + play_width * scale;
    int score = game.getScore();
    int length = game.getSnake().getLength();

    const int pad = 15;
    const int textTop = mv_y + 135;
    const int textBottom = mv_y + 185 + 30 * 6 + 25;

    int boxX = x - pad;
    int boxY = textTop - pad;
    int boxW = MeasureText("---Control---", 30) + 2 * pad;
    int boxH = textBottom - textTop + 2 * pad;

    DrawRectangle(boxX, boxY, boxW, boxH, Fade(BLACK, 0.7f));
    DrawRectangleLinesEx({(float)boxX, (float)boxY, (float)boxW, (float)boxH}, 1.0f, DARKGRAY);

    DrawText(TextFormat("Score: %d", score), x, mv_y, 30, PURPLE );
    DrawText(TextFormat("Length: %d", length), x, mv_y + 35, 30, PINK );
    DrawText(TextFormat("Record: %d", curRec), x, mv_y + 70, 30, GOLD );

    DrawText(TextFormat("---Control---"), x, mv_y + 135, 30, LIGHTGRAY );
    DrawText(TextFormat("Left: A"), x, mv_y + 175, 25, WHITE );
    DrawText(TextFormat("Right: D"), x, mv_y + 175 + 30, 25, WHITE );
    DrawText(TextFormat("Down: S"), x, mv_y + 175 + 30 * 2, 25, WHITE );
    DrawText(TextFormat("Up: W"), x, mv_y + 175 + 30 * 3, 25, WHITE );
    DrawText(TextFormat("Pause: P"), x, mv_y + 185 + 30 * 4, 25, YELLOW );
    DrawText(TextFormat("Restart: R"), x, mv_y + 185 + 30 * 5, 25, YELLOW );
    DrawText(TextFormat("Exit: Q"), x, mv_y + 185 + 30 * 6, 25, RED );


    if (game.isGameOver()) {
        DrawRectangle(mv_x, mv_y, fieldW, fieldH, Fade(BLACK, 0.6f));
        if (newRec > curRec) {
            const char* line1 = "GAME OVER";
            const char* line2 = TextFormat("NEW RECORD - %d", newRec);
            const char* line3 = "Press R to restart";

            int text1 = MeasureText(line1, 50);
            int text2 = MeasureText(line2, 30);
            int text3 = MeasureText(line3, 24);

            DrawText(line1, centerX - text1 / 2, centerY - 60, 50, WHITE);
            DrawText(line2, centerX - text2 / 2, centerY - 7, 30, GOLD);
            DrawText(line3, centerX - text3 / 2, centerY + 30, 24, WHITE);
        } else {
            const char* line1 = "GAME OVER";
            const char* line2 = TextFormat("Press R to restart");

            int text1 = MeasureText(line1, 50);
            int text2 = MeasureText(line2, 24);

            DrawText(line1, centerX - text1 / 2, centerY - 40, 50, WHITE);
            DrawText(line2, centerX - text2 / 2, centerY + 15, 24, WHITE);
        }
    }else if (game.isPaused()) {
        DrawRectangle(mv_x, mv_y, fieldW, fieldH, Fade(BLACK, 0.6f));
        int text_1 = MeasureText("PAUSED", 50);
        DrawText("PAUSED", centerX - text_1 / 2, centerY - 40, 50, WHITE);
        int text_2 = MeasureText("Press P to continue", 24);
        DrawText("Press P to continue", centerX - text_2 / 2, centerY + 15, 24, WHITE);
    }else if (game.isWin()) {
        DrawRectangle(mv_x, mv_y, fieldW, fieldH, Fade(BLACK, 0.6f));
        int text_1 = MeasureText("YOU WIN", 50);
        DrawText("YOU WIN", centerX - text_1 / 2, centerY - 40, 50, GOLD);
        int text_2 = MeasureText("Press R to restart", 24);
        DrawText("Press R to restart", centerX - text_2 / 2, centerY + 15, 24, WHITE);
    }
}
