#ifndef SNAKE_GAME_HPP
#define SNAKE_GAME_HPP

#include "field.hpp"
#include "snake.hpp"

class Game {
public:
    Game();

    void update();
    void restart();

    void moveUp();
    void moveLeft();
    void moveDown();
    void moveRight();

    void pause();

    bool isPaused() const;
    bool isGameOver() const;
    bool isWin() const;

    const Field& getField() const;
    const Snake& getSnake() const;
    int getScore() const;

private:
    Field field_;
    Snake snake_;

    int score_;

    bool gameOver_;
    bool paused_;
};


#endif
