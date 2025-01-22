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

template <typename Member>
struct GeneticAlgorithm {
    GeneticAlgorithm(const GroupingEvaluator &evaluator);
    void reset();
    void timeTick();
    void reevaluate();
    Member getCurrentBest();

private:
    std::vector<SharedPointer<Member>> population;
    GroupingEvaluator evaluator;
    SharedPointer<Member> currentBest;
    double currentBestScore = numeric_limits<double>::max();
};





//
// Created by Emilia on 29.12.2024.
//

#include "GeneticAlgorithm.h"
#include "Constants.h"
#include "Random.h"
#include "../SharedPointer/SharedPointer.h"


template <typename Member>
GeneticAlgorithm<Member>::GeneticAlgorithm(const GroupingEvaluator &evaluator) :
  evaluator(evaluator),currentBest(SharedPointer<Member>(nullptr)) {
    vector<SharedPointer<Member>> population;
    population.reserve(populationSize);
    for (int i = 0; i < populationSize; i++) {
        auto member = Member(evaluator.getNumberOfPoints(),evaluator.getUpperBound());
        population.emplace_back(member);
    }
    this->population = population;
    reevaluate();
}

template <typename Member>
void GeneticAlgorithm<Member>::reset() {
    vector<SharedPointer<Member>> population;
    population.reserve(populationSize);
    for (int i = 0; i < populationSize; i++) {
        auto member = Member(evaluator.getNumberOfPoints(),evaluator.getUpperBound());
        population.emplace_back(member);
    }
    this->population = population;
    currentBestScore = numeric_limits<double>::max();
}


template <typename Member>
void GeneticAlgorithm<Member>::timeTick() {
    const std::uniform_int_distribution indexDistribution(0, populationSize - 1);
    std::vector<SharedPointer<Member>> newPopulation;
    newPopulation.reserve(populationSize);
    while (newPopulation.size() < populationSize) {
        int index1 = Random::randomInt(indexDistribution);
        int index2 = Random::randomInt(indexDistribution);
        Member parent1 = *population[index1];
        if (parent1.evaluate(evaluator) > population[index2]->evaluate(evaluator)) {
            parent1 = *population[index2];
        }
        index1 = Random::randomInt(indexDistribution);
        index2 = Random::randomInt(indexDistribution);
        Member parent2 = *population[index1];
        if (parent2.evaluate(evaluator) > population[index2]->evaluate(evaluator)) {
            parent2 = *population[index2];
        }
        if (Random::probabilityCheck(crossRate)) {
            auto [child1, child2] = parent1.cross(parent2);
            newPopulation.emplace_back(child1);
            newPopulation.emplace_back(child2);
        }
        else {
            newPopulation.emplace_back(parent1);
            newPopulation.emplace_back(parent2);
        }
    }
    population = newPopulation;
    reevaluate();
}


template <typename Member>
void GeneticAlgorithm<Member>::reevaluate() {
    for (auto pointer : population) {
        if (const double evaluation = pointer->evaluate(evaluator); evaluation < currentBestScore) {
            currentBest = pointer;
            currentBestScore = evaluation;
        }
    }
}

template <typename Member>
Member GeneticAlgorithm<Member>::getCurrentBest() {
    return *currentBest;
}





#endif //GENETICALGORITHM_H
