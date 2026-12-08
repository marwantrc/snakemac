#ifndef POSITION_HPP
#define POSITION_HPP

struct position{
    int x{0};
    int y{0};

    // modifie la condition de vérité de l'opérateur ==
    bool operator==(position const &a, position const &b){
        return a.x == b.x && a.y == b.y;
    }
}
#endif
