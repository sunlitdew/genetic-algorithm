//
// Created by Emilia on 29.12.2024.
//

#ifndef GENETICALGORITHM_H
#define GENETICALGORITHM_H
#include "GroupingEvaluator.h"
#include <vector>

#include "Member.h"
#include "MemberDefs.h"
#include "../SharedPointer/SharedPointer.h"
using namespace GroupingChallenge;

struct GeneticAlgorithm {
    GeneticAlgorithm(const GroupingEvaluator &evaluator);
    void reset();
    void timeTick();
    void reevaluate();
    SimpleMember getCurrentBest();

private:
    std::vector<SharedPointer<SimpleMember>> population;
    GroupingEvaluator evaluator;
    SharedPointer<SimpleMember> currentBest;
    double currentBestScore = numeric_limits<double>::max();
};



#endif //GENETICALGORITHM_H
