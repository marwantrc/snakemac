#include <random>

#include "grid.hpp"
#include "snake.hpp"
#include "food.hpp"

// module random de la librairie sil de Jules copiée-collée sans vergogne après de nombreuses tentatives infructueuses de faire fonctionner le random par moi-même
static auto& generator()
{
    static std::default_random_engine gen{std::random_device{}()};
    return gen;
}

int random_int(int min, int max)
{
    std::uniform_int_distribution<int> distribution{min, max - 1};
    return distribution(generator());
}

float random_float(float min, float max)
{
    std::uniform_real_distribution<float> distribution{min, max};
    return distribution(generator());
}

bool true_with_probability(float probability_of_beeing_true)
{
    return random_float(0.f, 1.f) < probability_of_beeing_true;
}

void set_random_seed(int seed)
{
    generator().seed(seed);
}

void Food::spawn_food(Grid grid, Snake snake)
{
    ; // Distribution uniforme entre 0 et 100
    int random_x {random_int(0, grid.width)};
    int random_y {random_int(0, grid.height)};

    pos = {random_x, random_y};

    // check si la nourriture est pas déjà à la position d'un mur ou du snake
    while(grid.is_wall(pos) or snake.is_snake(pos)){
        int random_x {random_int(0, grid.width)};
        int random_y {random_int(0, grid.height)};

        pos = {random_x, random_y};
    }
}

void Food::grow_snake(Grid grid, Snake& snake)
{
    if(pos == snake.body[0]){
        snake.body.push_back(snake.body.back());
        spawn_food(grid, snake);
        score++ ;
    }
}