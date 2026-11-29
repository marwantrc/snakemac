#ifndef SNAKE_HPP
#define SNAKE_HPP

#include <vector>
#include "grid.hpp"
#include "position.hpp"

struct Snake{
    std::vector<position> body{
        {0,0}
    };
    position head = body[0];

    enum class Direction{
        up,
        down,
        left,
        right
    };

    int score{0};
};

#endif