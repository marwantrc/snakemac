#ifndef SNAKE_HPP
#define SNAKE_HPP

#include <vector>
#include <terminal_ctrl.hpp>

#include "grid.hpp"
#include "position.hpp"


struct Snake{
    std::vector<position> body{
        {0,0}
    };

    enum class Direction{
        up,
        down,
        left,
        right
    };

    Direction snake_dir = Direction::right;
    Direction last_snake_dir = Direction::right;

    int score{0};

    void init_snake(position start_pos, int start_size);
    void move_snake();

    bool hurting_himself();
    bool hurting_wall(Grid& grid);

    bool is_snake(position tile);
    void change_direction(terminal_ctrl::KeyCode key);
};

#endif