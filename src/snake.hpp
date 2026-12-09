#ifndef SNAKE_SNAKE_HPP
#define SNAKE_SNAKE_HPP

#include "base-types.hpp"

class Snake {
public:
    Snake();

    void move(bool hasEaten);
    void turn(int newDirection);
    void spawn();

    int getLength() const;
    int getDirection() const;
    bool isLife() const;
    Point getPos() const;
    Point getNextPos() const;
    bool occupies(int x, int y) const;

private:
    int length_;
    int direction_; // 0 - up | 1 - left | 2 - down | 3 - right
    int nextDirection_;
    int form_[field_height][field_width];
    bool life_;
    Point curPos_;
};


#endif
