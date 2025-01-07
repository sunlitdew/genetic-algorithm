#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include "GroupingEvaluator.h"
#include <random>
#include <vector>

#include "../GeneticAlgorithm/GeneticAlgorithm.h"

using namespace std;

namespace GroupingChallenge
{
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
		GeneticAlgorithm geneticAlgorithm;

		mt19937* randomEngine;
	};
}

#endif
