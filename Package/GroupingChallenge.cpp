#include "GaussianGroupingEvaluatorFactory.h"
#include "GroupingEvaluator.h"
#include "Optimizer.h"
#include "../GeneticAlgorithm/Constants.h"

using namespace GroupingChallenge;

int main()
{
	GaussianGroupingEvaluatorFactory evaluatorFactory(5, 100);


	for (int i = 0; i < 10; i++) {
		evaluatorFactory.addDimension(-100, 100, 1.0, 1.0);
	}

	GroupingEvaluator* evaluator = evaluatorFactory.createEvaluator();

	Optimizer optimizer(*evaluator);

	optimizer.initialize();

	for (int i = 0; i < maxGenerations; i++)
	{
		std::cout << "Generation " << i + 1 << ": ";
		optimizer.runIteration();
	}

	delete evaluator;

	return 0;
}
