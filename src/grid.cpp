#include <iostream>

#include "grid.hpp"

// dessiner un grid
void Grid::draw_grid(){

    for(int y{0}; y <= height; y++)
    {
        for(int x{0}; x <= width; x++)
        {
            if((y == 0 or y == height) or (x == 0 or x == width)){
                std::cout << "X";

            } else {
                std::cout << " ";
            }
        }
        std::cout << "\n";
    }
}

// prend 2 coordonnées en entrée et regarde si la position correspond à un mur
bool Grid::is_wall(int x, int y){
    if((y == 0 or y == height) or (x == 0 or x == width)){
        return true;
    } else {
        return false;
    }
}
