#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include "GroupingEvaluator.h"
#include <random>
#include <vector>

#include "../GeneticAlgorithm/GeneticAlgorithm.h"

using namespace std;

namespace GroupingChallenge
{
	template <typename Algorithm>
	class Optimizer
	{
	public:
		Optimizer(GroupingEvaluator& evaluator);

		void initialize();
		void runIteration();

		vector<int>* getCurrentBest() { return &currentBest; }

	private:
		GroupingEvaluator& evaluator;

		double currentBestFitness = numeric_limits<double>::max();
		vector<int> currentBest;
		Algorithm algorithm;
	};
}



#include <iostream>
#include "../GeneticAlgorithm/Random.h"

using namespace GroupingChallenge;

template <typename Algorithm>
Optimizer<Algorithm>::Optimizer(GroupingEvaluator& evaluator)
	: evaluator(evaluator), algorithm(Algorithm(evaluator)){}

template <typename Algorithm>
void Optimizer<Algorithm>::initialize()
{
	currentBestFitness = std::numeric_limits<double>::max();
	algorithm.reset();
	currentBest.clear();
	currentBest.resize(evaluator.getNumberOfPoints());
}

template <typename Algorithm>
void Optimizer<Algorithm>::runIteration()
{
	algorithm.timeTick();
	currentBest = algorithm.getCurrentBest().getSolution();
	currentBestFitness = algorithm.getCurrentBest().evaluate(evaluator);

	std::cout<<currentBestFitness;
}


#endif
