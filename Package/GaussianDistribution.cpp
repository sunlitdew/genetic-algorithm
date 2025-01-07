//
// Created by Emilia on 27.12.2024.
//

#include "GaussianDistribution.h"

using namespace GroupingChallenge;
GaussianDistribution::GaussianDistribution(const double mean, const double stdDev, std::mt19937& randomEngine)
    : normalDistribution(mean, stdDev), randomEngine(randomEngine)
{
}

double GaussianDistribution::generateRandomNumber()
{
    return normalDistribution(randomEngine);
}