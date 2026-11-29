#ifndef GRID_HPP
#define GRID_HPP

#include <vector>
#include "position.hpp"

struct Grid
{
    // dimensions du plateau
    int width{0};
    int height{0};

    // positions des murs du plateau
    std::vector<position> walls{};

    void init_walls();
    bool is_wall(position tile);
};

#endif