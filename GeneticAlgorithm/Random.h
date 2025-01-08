//
// Created by Emilia on 07.01.2025.
//

#ifndef RANDOM_H
#define RANDOM_H
#include <random>

struct Random {
    static std::mt19937 generator;
};

inline std::random_device rnd;
inline std::mt19937 Random::generator = std::mt19937(rnd());


#endif //RANDOM_H
