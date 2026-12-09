#ifndef POSITION_HPP
#define POSITION_HPP

struct position{
    int x{0};
    int y{0};

    bool operator==(position const &b) const {
        return x == b.x && y == b.y;
    }
};

#endif
