#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

#include <terminal_ctrl.hpp>

#include "position.hpp"
#include "grid.hpp"
#include "snake.hpp"
#include "food.hpp"


bool running {true};

// état du jeu
enum class GameState {
    menu,
    game,
    gameover,
};

GameState state {GameState::menu};

// dessine le menu du jeu
void draw_menu()
{
    std::cout << "Snake template\n";
    std::cout << "Appuyez sur Echap pour quitter\n";
    std::cout << "Lancez le jeu avec Entrée\n";
}

Grid grid{20, 20};
Snake snake{};
Food food{};

// initialise le jeu
void start_new_game()
{
    state = GameState::game;
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);
    grid.init_walls();
    snake.init_snake({1, 5}, 3);
    food.spawn_food(grid, snake);
}

// dessine le jeu
void draw()
{
    for(int y{0}; y <= grid.height; y++)
    {
        for(int x{0}; x <= grid.width; x++)
        {
            // dessine le tableau
            if(grid.is_wall({x, y})){
                std::cout << "X";
            } else if (snake.is_snake({x, y})){
                std::cout << "o";
            } else if(x == food.pos.x and y == food.pos.y){
                std::cout << "Z";
            } else {
                std::cout << " ";
            }
        }
        std::cout << "\n";
    }
}


// revient au menu depuis le jeu, et quitte le jeu depuis le menu
void retour(){
    if(state == GameState::menu){
        running = false;
    } else if(state == GameState::game){
        state = GameState::menu;
    }
}

int main() {
    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    while (running) {
        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        // fonctions appellées sur le menu
        if(state == GameState::menu){
            draw_menu();
        }
        
        if(state == GameState::game){
            snake.move_snake();
            draw();
        }

        // Vide toutes les touches en attente sans bloquer la boucle de jeu
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {

            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                retour();
            }

            if (*key == terminal_ctrl::KeyCode::KEY_ENTER and state == GameState::menu) {
                start_new_game();
            }
            
            if (state == GameState::game){
                snake.change_direction(*key);
            }
        }

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();
}