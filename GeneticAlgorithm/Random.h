//
// Created by Emilia on 07.01.2025.
//

#ifndef RANDOM_H
#define RANDOM_H
#include <random>

struct Random {
    static bool probabilityCheck(const double probability) {
        return chanceDistribution(generator) < probability;
    }
    static int randomInt(const int min = 0, const int max = 1) {
        std::uniform_int_distribution distribution(min, max);
        return distribution(generator);
    }
    static int randomInt(std::uniform_int_distribution<> distribution) {
        return distribution(generator);
    }

private:
    static std::mt19937 generator;
    static std::uniform_real_distribution<> chanceDistribution;
};

inline std::random_device rnd;
inline std::uniform_real_distribution<> Random::chanceDistribution(0, 1.0);
inline std::mt19937 Random::generator = std::mt19937(rnd());


#endif //RANDOM_H
