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
bool set_grid {false};
bool use_zqsd {false};

// état du jeu
enum class GameState {
    menu,
    choice,
    settings,
    game,
    gameover,
};

GameState state {GameState::menu};

// Pour dessiner l'indication d'une touche à l'écran
void draw_key(std::string key, std::string desc,terminal_ctrl::ColorCode color){
    terminal_ctrl::set_text_color(color);
    terminal_ctrl::set_font_style(terminal_ctrl::FontStyle::BOLD);
    std::cout << "["<< key <<"]";
    terminal_ctrl::restore_default_attributes();
    std::cout << desc <<"\n";
}


// dessine le menu du jeu
void draw_menu()
{
    terminal_ctrl::set_text_color(terminal_ctrl::ColorCode::LIGHTCYAN);

    std::cout << "╔════════════════╗\n";
    std::cout << "║    A BASIC     ║\n";
    std::cout << "║   ▄▖▖ ▖▄▖▖▖▄▖  ║\n";
    std::cout << "║   ▚ ▛▖▌▌▌▙▘▙▖  ║\n";
    std::cout << "║   ▄▌▌▝▌▛▌▌▌▙▖  ║\n";
    std::cout << "║                ║\n";
    std::cout << "╚════════════════╝\n";
    
    
    terminal_ctrl::restore_default_attributes();
    
    std::cout << "\n";
    
    draw_key("ENTER", " : Lancer le jeu", terminal_ctrl::ColorCode::LIGHTCYAN);
    draw_key("C", "     : Options", terminal_ctrl::ColorCode::LIGHTCYAN);

    std::cout << "\n";
    
    draw_key("ECHAP", " : Quitter le jeu", terminal_ctrl::ColorCode::RED);

    std::cout << "\n";

    terminal_ctrl::set_text_color(terminal_ctrl::ColorCode::GREY);
    terminal_ctrl::set_font_style(terminal_ctrl::FontStyle::ITALIC);
    std::cout << "════════════════════\n";
    std::cout << "ZAZA - Projet de cours pour l'IMAC\n";
}

// on initialise les objets
Grid grid{1, 1};
Snake snake{};
Food food{};

void draw_choice()
{
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);

    terminal_ctrl::set_text_color(terminal_ctrl::ColorCode::LIGHTCYAN);
    terminal_ctrl::set_font_style(terminal_ctrl::FontStyle::BOLD);
    std::cout << "╔════════════════════════════╗\n";
    std::cout << "║     TAILLE DU PLATEAU      ║\n";
    std::cout << "╚════════════════════════════╝\n";
    terminal_ctrl::restore_default_attributes();

    std::cout << "\n";

    draw_key("1", " : Petit  (15x15)  ▪", terminal_ctrl::ColorCode::LIGHTCYAN);
    draw_key("2", " : Moyen  (20x20)  ▪▪", terminal_ctrl::ColorCode::LIGHTCYAN);
    draw_key("3", " : Grand  (30x30)  ▪▪▪", terminal_ctrl::ColorCode::LIGHTCYAN);

    std::cout << "\n";

    draw_key("ECHAP", " : Retour", terminal_ctrl::ColorCode::RED);

}

void draw_settings()
{
    terminal_ctrl::set_text_color(terminal_ctrl::ColorCode::LIGHTCYAN);
    std::cout << "╔═════════════╗\n";
    std::cout << "║   OPTIONS   ║\n";
    std::cout << "╚═════════════╝\n\n";
    terminal_ctrl::restore_default_attributes();

    draw_key("1", " : ZQSD activé", terminal_ctrl::ColorCode::LIGHTCYAN);
    draw_key("2", " : ZQSD désactivé", terminal_ctrl::ColorCode::LIGHTCYAN);

    std::cout << "\n";

    if (use_zqsd) {
        terminal_ctrl::set_text_color(terminal_ctrl::ColorCode::LIGHTGREEN);
        std::cout << "ZQSD activé\n";
        terminal_ctrl::restore_default_attributes();

    } else {
        terminal_ctrl::set_text_color(terminal_ctrl::ColorCode::LIGHTRED);
        std::cout << "ZQSD désactivé\n";
        terminal_ctrl::restore_default_attributes();

    }

    std::cout << "\n";

    draw_key("ECHAP", " : Retour", terminal_ctrl::ColorCode::RED);
}

void draw_game_over(){
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);

    terminal_ctrl::set_text_color(terminal_ctrl::ColorCode::LIGHTRED);
    terminal_ctrl::set_font_style(terminal_ctrl::FontStyle::BOLD);
    std::cout << "╔═════════════════╗\n";
    std::cout << "║    GAME OVER    ║\n";
    std::cout << "╚═════════════════╝\n";
    terminal_ctrl::restore_default_attributes();

    std::cout << "\n";
    terminal_ctrl::set_text_color(terminal_ctrl::ColorCode::LIGHTCYAN);
    terminal_ctrl::set_font_style(terminal_ctrl::FontStyle::BOLD);
    std::cout << "Score : ";
    std::cout << food.score;
    terminal_ctrl::restore_default_attributes();
    std::cout << "\n\n";

    draw_key("ENTER", " : Relancer une partie", terminal_ctrl::ColorCode::LIGHTCYAN);

    std::cout << "\n";

    draw_key("ECHAP", " : Retour", terminal_ctrl::ColorCode::RED);

}

// initialise le jeu
void start_new_game()
{
    state = GameState::game;
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);
    grid.init_walls();
    snake.init_snake({1, 5}, 3);
    food.spawn_food(grid, snake);
    food.score = 0;
}

void choose_size(int size)
{
    grid.width = size;
    grid.height = size;
    start_new_game();
}

// dessine le jeu
void draw()
{
    for(int y{0}; y <= grid.height; y++)
    {
        for(int x{0}; x <= grid.width; x++)
        {
            if(grid.is_wall({x, y})){
                terminal_ctrl::set_text_color(terminal_ctrl::ColorCode::WHITE);
                std::cout << "▒▒";
            } else if (snake.is_snake({x, y})){
                terminal_ctrl::set_text_color(terminal_ctrl::ColorCode::LIGHTCYAN);
                std::cout << "██";
            } else if(x == food.pos.x and y == food.pos.y){
                terminal_ctrl::set_text_color(terminal_ctrl::ColorCode::LIGHTRED);
                std::cout << "● ";
            } else {
                std::cout << "  ";
            }
        }
        std::cout << "\n";
    }
    std::cout << "\nScore : " << food.score << "\n";
}

// revient au menu depuis le jeu, et quitte le jeu depuis le menu
void retour(){
    if(state == GameState::menu){
        running = false;
    } else if(state == GameState::game or state == GameState::gameover or state == GameState::choice or state == GameState::settings){
        state = GameState::menu;
    }
}

int main() {
    // mode raw linux
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    // cache le curseur
    terminal_ctrl::set_cursor_visibility(false);

    while (running) {
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        // fonctions appellées sur le menu et le jeu
        if(state == GameState::menu){
            draw_menu();
        }

        if(state == GameState::choice){
            draw_choice();
        }

        if (state == GameState::settings) {
            draw_settings();
        }
        
        if(state == GameState::game){
            snake.move_snake();
            
            // collisions
            if(snake.hurting_himself() or snake.hurting_wall(grid)){
                state = GameState::gameover;
            }

            food.grow_snake(grid, snake);
            draw();

        }

        if(state == GameState::gameover){
            draw_game_over();
        }

        // touches non bloquantes
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {

            std::cout << static_cast<int>(*key) << std::flush;
            if (key == terminal_ctrl::KeyCode::KEY_ESCAPE){
                retour();
            }

            if (key == terminal_ctrl::KeyCode::KEY_ENTER){
                if (state == GameState::menu){
                    state = GameState::choice;
                } else if (state == GameState::gameover){
                    start_new_game();
                } 
            }

            if (state == GameState::menu) {
                if (key == terminal_ctrl::KeyCode::KEY_c) {
                    state = GameState::settings;
                }
            }

            if (state == GameState::choice){
                if      (key == terminal_ctrl::KeyCode::KEY_1) choose_size(15);
                else if (key == terminal_ctrl::KeyCode::KEY_2) choose_size(20);
                else if (key == terminal_ctrl::KeyCode::KEY_3) choose_size(30);
            }


            if (state == GameState::settings) {
                if (key == terminal_ctrl::KeyCode::KEY_1) {
                    use_zqsd = true;
                    state = GameState::menu;
                }
                if (key == terminal_ctrl::KeyCode::KEY_2) {
                    use_zqsd = false;
                    state = GameState::menu;
                }
            }
                        
            if (state == GameState::game) {
                terminal_ctrl::KeyCode k = *key;

                if (use_zqsd) {
                    if (k == terminal_ctrl::KeyCode::KEY_z) {
                        k = terminal_ctrl::KeyCode::KEY_UP;
                    }
                    if (k == terminal_ctrl::KeyCode::KEY_q) {
                        k = terminal_ctrl::KeyCode::KEY_LEFT;
                    }
                    if (k == terminal_ctrl::KeyCode::KEY_s) {
                        k = terminal_ctrl::KeyCode::KEY_DOWN;
                    }
                    if (k == terminal_ctrl::KeyCode::KEY_d) {
                        k = terminal_ctrl::KeyCode::KEY_RIGHT;
                    }
                }

                snake.change_direction(k);
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    terminal_ctrl::restore_default_attributes();
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();
}