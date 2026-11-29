#ifndef GRID_HPP
#define GRID_HPP

struct Grid{
    int width{0};
    int height{0};

    void draw_grid();
    bool is_wall(int x, int y);
};

#endif