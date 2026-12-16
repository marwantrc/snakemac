#include <iostream>

#include "grid.hpp"

void Grid::init_walls(){
    for(int x{0}; x <= width; x++){
        for(int y{0}; y <= height; y++){
            if((x == 0 or x == width) or (y == 0 or y == height)){
                walls.push_back({x,y});
            }
        }
    }
}

bool Grid::is_wall(position tile){
    if((tile.x <= 0 or tile.x >= width) or (tile.y <= 0 or tile.y >= height)){
        return true;
    } else{
        return false;
    }
}