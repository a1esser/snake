#include "game.hpp"

Game::Game() {
    score_ = 0;

    snake_.spawn();

    gameOver_ = false;
    paused_ = false;
}

void Game::restart() {
    score_ = 0;

    snake_.spawn();

    gameOver_ = false;
    paused_ = false;

    field_ = Field();
}

//------------------------------------------------------------

void Game::update() {
    if (isGameOver() || isPaused()) {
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
        field_.spawnFood();
    }
}

//------------------------------------------------------------

void Game::moveUp() {
    if (!isGameOver() && !isPaused()) {
        snake_.turn(0);
    }
}

void Game::moveLeft() {
    if (!isGameOver() && !isPaused()) {
        snake_.turn(1);
    }
}

void Game::moveDown() {
    if (!isGameOver() && !isPaused()) {
        snake_.turn(2);
    }
}

void Game::moveRight() {
    if (!isGameOver() && !isPaused()) {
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
    if (isGameOver()) {
        return;
    }
    paused_ = !paused_;
}
