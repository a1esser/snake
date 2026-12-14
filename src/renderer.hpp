#ifndef SNAKE_RENDERER_HPP
#define SNAKE_RENDERER_HPP
#include "game.hpp"


class Renderer {
public:
    void draw(const Game& game, int curRec ,int newRec);
    void drawLobby(int bestScore);

private:
    void drawField(const Field& field);
    void drawSnake(const Snake& snake);
    void drawInfo(const Game& game, int curRec, int newRec);
};


#endif
