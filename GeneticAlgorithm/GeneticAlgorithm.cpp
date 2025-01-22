//
// Created by Emilia on 29.12.2024.
//

#include "GeneticAlgorithm.h"
#include "Constants.h"
#include "Random.h"
#include "../SharedPointer/SharedPointer.h"

GeneticAlgorithm::GeneticAlgorithm(const GroupingEvaluator &evaluator) :
  evaluator(evaluator),currentBest(SharedPointer<SimpleMember>(nullptr)) {
    vector<SharedPointer<SimpleMember>> population;
    population.reserve(populationSize);
    for (int i = 0; i < populationSize; i++) {
        auto member = SimpleMember(evaluator.getNumberOfPoints(),evaluator.getUpperBound());
        population.emplace_back(member);
    }
    this->population = population;
    reevaluate();
}

void GeneticAlgorithm::reset() {
    vector<SharedPointer<SimpleMember>> population;
    population.reserve(populationSize);
    for (int i = 0; i < populationSize; i++) {
        auto member = SimpleMember(evaluator.getNumberOfPoints(),evaluator.getUpperBound());
        population.emplace_back(member);
    }
    this->population = population;
    currentBestScore = numeric_limits<double>::max();
}


void GeneticAlgorithm::timeTick() {
    const std::uniform_int_distribution indexDistribution(0, populationSize - 1);
    std::vector<SharedPointer<SimpleMember>> newPopulation;
    newPopulation.reserve(populationSize);
    while (newPopulation.size() < populationSize) {
        int index1 = Random::randomInt(indexDistribution);
        int index2 = Random::randomInt(indexDistribution);
        SimpleMember parent1 = *population[index1];
        if (parent1.evaluate(evaluator) > population[index2]->evaluate(evaluator)) {
            parent1 = *population[index2];
        }
        index1 = Random::randomInt(indexDistribution);
        index2 = Random::randomInt(indexDistribution);
        SimpleMember parent2 = *population[index1];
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


void GeneticAlgorithm::reevaluate() {
    for (auto pointer : population) {
        if (const double evaluation = pointer->evaluate(evaluator); evaluation < currentBestScore) {
            currentBest = pointer;
            currentBestScore = evaluation;
        }
    }
}

SimpleMember GeneticAlgorithm::getCurrentBest() {
    return *currentBest;
}


