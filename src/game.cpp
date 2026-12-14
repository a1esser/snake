#include "game.hpp"

Game::Game() {
    score_ = 0;

    snake_.spawn();

    gameOver_ = false;
    paused_ = false;

    field_.spawnFood(snake_);
}

void Game::restart() {
    score_ = 0;

    snake_.spawn();

    gameOver_ = false;
    paused_ = false;

    field_ = Field();
    field_.spawnFood(snake_);
}

//------------------------------------------------------------

void Game::update() {
    if (isGameOver() || isPaused() || isWin()) {
        return;
    }

    if (field_.isWall(snake_.getNextPos())) {
        gameOver_ = true;
        return;
    }

    bool hasEaten = field_.eatFoodAt(snake_.getNextPos());
    snake_.move(hasEaten);

    if (!snake_.isLife()) {
        gameOver_ = true;
        return;
    }

    if (hasEaten) {
        score_ += 10;
        if (isWin()) {
            return;
        }
        field_.spawnFood(snake_);
    }
}

//------------------------------------------------------------

void Game::moveUp() {
    if (!isGameOver() && !isPaused() && !isWin()) {
        snake_.turn(0);
    }
}

void Game::moveLeft() {
    if (!isGameOver() && !isPaused() && !isWin()) {
        snake_.turn(1);
    }
}

void Game::moveDown() {
    if (!isGameOver() && !isPaused() && !isWin()) {
        snake_.turn(2);
    }
}

void Game::moveRight() {
    if (!isGameOver() && !isPaused() && !isWin()) {
        snake_.turn(3);
    }
}

//------------------------------------------------------------

bool Game::isPaused() const {
    return paused_;
}

bool Game::isGameOver() const {
    return gameOver_;
}

bool Game::isWin() const {
    return snake_.getLength() == play_width * play_height;
}

const Field& Game::getField() const {
    return field_;
}

const Snake& Game::getSnake() const {
    return snake_;
}

int Game::getScore() const {
    return score_;
}

//------------------------------------------------------------

void Game::pause() {
    if (isGameOver() || isWin()) {
        return;
    }
    paused_ = !paused_;
}
