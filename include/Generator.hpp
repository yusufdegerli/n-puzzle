#ifndef GENERATOR_HPP
#define GENERATOR_HPP

#include "Board.hpp"

class Generator {
public:
    static Board generateRandom(int size, bool solvable = true);
};

#endif
