//
// Created by Emilia on 29.12.2024.
//

#include "GeneticAlgorithm.h"
#include "Constants.h"
#include "../SharedPointer/SharedPointer.h"

GeneticAlgorithm::GeneticAlgorithm(const GroupingEvaluator &evaluator, std::mt19937 &generator) :
  evaluator(evaluator),currentBest(SharedPointer<Member>(nullptr)), generator(&generator) {
    vector<SharedPointer<Member>> population;
    population.reserve(populationSize);
    for (int i = 0; i < populationSize; i++) {
        auto member = Member(evaluator.getNumberOfPoints(),evaluator.getUpperBound(),generator);
        population.emplace_back(member);
    }
    this->population = population;
    reevaluate();
}

void GeneticAlgorithm::reset() {
    vector<SharedPointer<Member>> population;
    population.reserve(populationSize);
    for (int i = 0; i < populationSize; i++) {
        auto member = Member(evaluator.getNumberOfPoints(),evaluator.getUpperBound(),*generator);
        population.emplace_back(member);
    }
    this->population = population;
    currentBestScore = numeric_limits<double>::max();
}


void GeneticAlgorithm::timeTick() {
    std::uniform_real_distribution chance(0.0, 1.0);
    std::uniform_int_distribution randomIndex(0, populationSize - 1);
    std::vector<SharedPointer<Member>> newPopulation;
    newPopulation.reserve(populationSize);
    while (newPopulation.size() < populationSize) {
        int index1 = randomIndex(*generator);
        int index2 = randomIndex(*generator);
        Member parent1 = *population[index1];
        if (parent1.evaluate(evaluator) > population[index2]->evaluate(evaluator)) {
            parent1 = *population[index2];
        }
        index1 = randomIndex(*generator);
        index2 = randomIndex(*generator);
        Member parent2 = *population[index1];
        if (parent2.evaluate(evaluator) > population[index2]->evaluate(evaluator)) {
            parent2 = *population[index2];
        }
        if (chance(*generator) < crossRate) {
            auto [child1, child2] = parent1.cross(parent2, *generator);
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

Member GeneticAlgorithm::getCurrentBest() {
    return *currentBest;
}


