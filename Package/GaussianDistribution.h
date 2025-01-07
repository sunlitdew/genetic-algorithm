//
// Created by Emilia on 27.12.2024.
//

#ifndef GAUSSIANDISTRIBUTION_H
#define GAUSSIANDISTRIBUTION_H
#include <random>

namespace GroupingChallenge {
    class GaussianDistribution
    {
    public:
        GaussianDistribution(double mean, double stdDev, std::mt19937& randomEngine);

        double generateRandomNumber();

    private:
        std::normal_distribution<double> normalDistribution;
        std::mt19937& randomEngine;
    };
}

#endif //GAUSSIANDISTRIBUTION_H
