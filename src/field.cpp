#include <cstdlib>
#include "field.hpp"

#include "snake.hpp"

Field::Field() {
    for (int i = 0; i < field_height; i++) {
        for (int j = 0; j < field_width; j++) {
            if (i == 0 || i == field_height - 1 || j == 0 || j == field_width - 1 ) {
                arr_[i][j] = 1;
            } else {
                arr_[i][j] = 0;
            }
        }
    }
}

//------------------------------------------------------------

bool Field::isWall(Point pos) const {
    if (pos.x < 0 || pos.x >= field_width || pos.y < 0 || pos.y >= field_height) {
        return true;
    }
    return arr_[pos.y][pos.x] == 1;
}

bool Field::eatFoodAt(Point pos) {
    if (arr_[pos.y][pos.x] == 2) {
        arr_[pos.y][pos.x] = 0;
        return true;
    }
    return false;
}

void Field::spawnFood(const Snake& snake) {
    int x, y;
    do {
        x = 1 + rand() % (field_width - 2);
        y = 1 + rand() % (field_height - 2);
    } while (arr_[y][x] != 0 || snake.occupies(x, y));
    arr_[y][x] = 2;
}

//------------------------------------------------------------

int Field::getWidth() const {
    return field_width;
}

int Field::getHeight() const {
    return field_height;
}

int Field::getCell(int row, int col) const {
    return arr_[row][col];
}

