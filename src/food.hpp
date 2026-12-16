#ifndef FOOD_HPP
#define FOOD_HPP

#include <vector>

#include "position.hpp"


struct Food
{
    // fait spawn la nourriture dans la map
    position pos{};
    int score{0};

    void spawn_food(Grid grid, Snake snake);
    void grow_snake(Grid grid, Snake& snake);
};

#endif