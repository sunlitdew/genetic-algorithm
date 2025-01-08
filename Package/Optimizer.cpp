#include "Optimizer.h"

#include <iostream>
#include <../GeneticAlgorithm/Constants.h>
#include <../GeneticAlgorithm/Random.h>

using namespace GroupingChallenge;

Optimizer::Optimizer(GroupingEvaluator& evaluator)
	: evaluator(evaluator), geneticAlgorithm(GeneticAlgorithm(evaluator)){}

void Optimizer::initialize()
{
	currentBestFitness = std::numeric_limits<double>::max();
	geneticAlgorithm.reset();
	currentBest.clear();
	currentBest.resize(evaluator.getNumberOfPoints());
}

void Optimizer::runIteration()
{
	geneticAlgorithm.timeTick();
	currentBest = geneticAlgorithm.getCurrentBest().getGenes();
	currentBestFitness = geneticAlgorithm.getCurrentBest().evaluate(evaluator);

	std::cout<<"Best Fitness: "<<currentBestFitness<<std::endl;
}
