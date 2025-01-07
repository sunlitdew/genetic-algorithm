#include "Optimizer.h"

#include <iostream>
#include <../GeneticAlgorithm/Constants.h>

using namespace GroupingChallenge;

Optimizer::Optimizer(GroupingEvaluator& evaluator)
	: evaluator(evaluator), geneticAlgorithm(GeneticAlgorithm(evaluator, *randomEngine)) {
	random_device seedGenerator;
	randomEngine = new std::mt19937();
	randomEngine->seed(seedGenerator());
}

void Optimizer::initialize()
{
	currentBestFitness = std::numeric_limits<double>::max();
	geneticAlgorithm.reset();
	currentBest.clear();
	currentBest.resize(evaluator.getNumberOfPoints());
}

void Optimizer::runIteration()
{
	for (int i = 0; i < maxGenerations; i++) {
		geneticAlgorithm.timeTick();
		currentBest = geneticAlgorithm.getCurrentBest().getGenes();
		currentBestFitness = geneticAlgorithm.getCurrentBest().evaluate(evaluator);
	}

	std::cout<<"Best Fitness: "<<currentBestFitness<<std::endl;

	vector<int> candidate(evaluator.getNumberOfPoints());

	uniform_int_distribution candidateDistribution(evaluator.getLowerBound(), evaluator.getUpperBound());

	for (int & i : candidate)
	{
		i = candidateDistribution(randomEngine);
	}

	if (const double candidateFitness = evaluator.evaluate(candidate); candidateFitness < currentBestFitness)
	{
		currentBest = candidate;
		currentBestFitness = candidateFitness;
	}
	std::cout << "Random solution:" << currentBestFitness << std::endl;
}
