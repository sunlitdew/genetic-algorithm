//
// Created by Emilia on 29.12.2024.
//

#ifndef GENETICALGORITHM_H
#define GENETICALGORITHM_H
#include <GroupingEvaluator.h>
#include <vector>

#include "Member.h"
#include "../SharedPointer/SharedPointer.h"
using namespace GroupingChallenge;

struct GeneticAlgorithm {
    GeneticAlgorithm(const GroupingEvaluator &evaluator, std::mt19937 &generator);
    void reset();
    void timeTick();
    void reevaluate();
    Member getCurrentBest();

private:
    std::vector<SharedPointer<Member>> population;
    GroupingEvaluator evaluator;
    SharedPointer<Member> currentBest;
    double currentBestScore = numeric_limits<double>::max();

    std::mt19937* generator;
};



#endif //GENETICALGORITHM_H
