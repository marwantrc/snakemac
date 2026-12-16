#include <iostream>

#include "snake.hpp"

// crée un snake en tableau de coordonnées
void Snake::init_snake(position start_pos, int size){
    body.clear();
    for(int x{0}; x < size; x++){
        body.push_back({start_pos.x-x, start_pos.y});
    }

    snake_dir = Direction::right;
}

// fait déplacer les coordonnées du snake
void Snake::move_snake(){
    if(body.size() <= 1){
        return;
    }

    // on fait suivre le reste du corps
    for(int x{static_cast<int>(body.size()) - 1}; x > 0; x--){
        body[x] = body[x - 1];
    }
    
    position& head = body[0];

    // on déplace la tête en fonction de la direction du snake
    switch (snake_dir)
    {
        case Direction::up:
            head = {head.x, head.y - 1};    
            break;
        case Direction::right:
            head = {head.x + 1, head.y};
            break;
        case Direction::left:
            head = {head.x - 1, head.y};
            break;
        case Direction::down:
            head = {head.x, head.y + 1};
            break;
    }

    // pour faire en sorte que le snake compare sa future dir avec la vraie dir qu'il avait avant, et pas juste celle de la touche pressée
    last_snake_dir = snake_dir;
}

// vérifie que le snake ne se heurte pas lui-même
bool Snake::hurting_himself(){

    for(int x{1}; x < static_cast<int>(body.size()); x++){
        if(body[0] == body[x]){
            return true;
        } 
    }
    return false;
}

// vérifie que le snake ne heurte pas un mur
bool Snake::hurting_wall(Grid& grid){
    
    for(int x{0}; x <= static_cast<int>(grid.walls.size()); x++){
        if(body[0] == grid.walls[x]){
            return true;
        }
    }
    return false;
}

// est-ce qu'une position donnée est celle d'un élément du snake
bool Snake::is_snake(position tile){
    for(int x{0}; x < static_cast<int>(body.size()); x++)
    {
        if (tile.x == body[x].x and tile.y == body[x].y)
        {
            return true;
        }
    }
    return false;
}

// on évite les demi-tours brusques 
void Snake::change_direction(terminal_ctrl::KeyCode key) {
    switch (key) {
        case terminal_ctrl::KeyCode::KEY_RIGHT:
            if (last_snake_dir != Direction::left) {
                snake_dir = Direction::right;
            }
            break;
            case terminal_ctrl::KeyCode::KEY_LEFT:
            if (last_snake_dir != Direction::right) {
                snake_dir = Direction::left;
            }
            break;
            case terminal_ctrl::KeyCode::KEY_UP:
            if (last_snake_dir != Direction::down) {
                snake_dir = Direction::up;
            }
            break;
            case terminal_ctrl::KeyCode::KEY_DOWN:
            if (last_snake_dir != Direction::up) {
                snake_dir = Direction::down;
            }
            break;
        default:
            break;
    }
}

