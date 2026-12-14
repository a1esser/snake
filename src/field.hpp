#ifndef SNAKE_FIELD_HPP
#define SNAKE_FIELD_HPP

#include "base-types.hpp"
#include "snake.hpp"

class Field {
public:
    Field();

    bool isWall(Point pos) const;
    bool eatFoodAt(Point pos);
    void spawnFood(const Snake& snake);

    int getWidth() const;
    int getHeight() const;
    int getCell(int row, int col) const;

private:
    int arr_[field_height][field_width];
};


#endif
