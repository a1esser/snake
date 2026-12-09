#include "snake.hpp"

static const int dx[4] = {0, -1, 0, 1};
static const int dy[4] = {-1, 0, 1, 0};

//------------------------------------------------------------

Snake::Snake() {
    spawn();
}

void Snake::spawn() {
    length_ = 1;
    direction_ = 0;
    nextDirection_ = 0;
    life_ = true;
    for (int i = 0; i < field_height; i++) {
        for (int j = 0; j < field_width; j++) {
            form_[i][j] = 0;
        }
    }
    curPos_ = {field_width  / 2, field_height / 2};
    form_[curPos_.y][curPos_.x] = length_;
}

//------------------------------------------------------------

void Snake::move(bool hasEaten) {
    direction_ = nextDirection_;

    curPos_.x += dx[direction_];
    curPos_.y += dy[direction_];

    if (curPos_.x < 0 || curPos_.x >= field_width ||
        curPos_.y < 0 || curPos_.y >= field_height) {
        life_ = false;
        return;
    }

    if (hasEaten) {
        length_++;
    } else {
        for (int y = 0; y < field_height; y++) {
            for (int x = 0; x < field_width; x++) {
                if (form_[y][x] > 0) {
                    form_[y][x]--;
                }
            }
        }
    }

    if (form_[curPos_.y][curPos_.x] > 0) {
        life_ = false;
        return;
    }

    form_[curPos_.y][curPos_.x] = length_;
}

void Snake::turn(int newDirection) {
    if ((direction_ + 2) % 4 != newDirection) {
        nextDirection_ = newDirection;
    }
}

bool Snake::occupies(int x, int y) const {
    return form_[y][x] > 0;
}

//------------------------------------------------------------

int Snake::getLength() const {
    return length_;
}

int Snake::getDirection() const{
    return direction_;
}

bool Snake::isLife() const {
    return life_;
}

Point Snake::getPos() const {
    return curPos_;
}

Point Snake::getNextPos() const {
    return {curPos_.x + dx[nextDirection_], curPos_.y + dy[nextDirection_]};
}