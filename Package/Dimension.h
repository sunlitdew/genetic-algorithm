//
// Created by Emilia on 27.12.2024.
//

#ifndef DIMENSION_H
#define DIMENSION_H
#include <random>


namespace GroupingChallenge {
    class Dimension
    {
    public:
        Dimension(double meanMin, double meanMax, double stdDevMin, double stdDevMax, std::mt19937& randomEngine);

        double generateRandomMean();
        double generateRandomStandardDeviation();

    private:
        const double DEFAULT_STD_DEV_VALUE = 1.0;

        std::uniform_real_distribution<double> meanUniformDistribution;
        std::uniform_real_distribution<double> stdDevUniformDistribution;
        std::mt19937& randomEngine;
    };
}


#endif //DIMENSION_H
