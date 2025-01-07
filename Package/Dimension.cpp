//
// Created by Emilia on 27.12.2024.
//

#include "Dimension.h"
using namespace GroupingChallenge;

Dimension::Dimension(const double meanMin, const double meanMax, const double stdDevMin, const double stdDevMax, std::mt19937& randomEngine)
    : meanUniformDistribution(std::min(meanMin, meanMax), std::max(meanMin, meanMax)),
      stdDevUniformDistribution(std::min(stdDevMin, stdDevMax), std::max(stdDevMin, stdDevMax)),
      randomEngine(randomEngine)
{
}

double Dimension::generateRandomMean()
{
    return meanUniformDistribution(randomEngine);
}

double Dimension::generateRandomStandardDeviation()
{
    double stdDev = stdDevUniformDistribution(randomEngine);

    if (stdDev <= 0)
    {
        stdDev = DEFAULT_STD_DEV_VALUE;
    }

    return stdDev;
}