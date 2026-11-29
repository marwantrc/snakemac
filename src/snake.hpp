#ifndef SNAKE_HPP
#define SNAKE_HPP

#include <vector>
#include "position.hpp"

struct Snake{
    std::vector<position> body{};
    position head = body[0];

    std::vector<int> direction{1, 0};
};

#endif