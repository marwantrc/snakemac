#ifndef POSITION_HPP
#define POSITION_HPP

struct position{
    int x{0};
    int y{0};

    // modifie la condition de vérité de l'opérateur ==
    bool operator==(const position& other) const = default;
};

#endif
