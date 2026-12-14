#ifndef SNAKE_BASE_TYPES_HPP
#define SNAKE_BASE_TYPES_HPP

const int play_width = 16;
const int play_height = 12;
const int field_width = play_width + 2;
const int field_height = play_height + 2;

const int scale = 35;
const int mv_x = 50;
const int mv_y = 50;

struct Point {
    int x;
    int y;
};

#endif
