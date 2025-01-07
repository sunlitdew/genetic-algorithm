#ifndef GAUSSIAN_GROUPING_EVALUATOR_FACTORY_H
#define GAUSSIAN_GROUPING_EVALUATOR_FACTORY_H

#include "GroupingEvaluator.h"
#include "Point.h"

#include <random>
#include <vector>

#include "Dimension.h"
#include "GaussianDistribution.h"

using namespace std;

namespace GroupingChallenge
{
	class GaussianGroupingEvaluatorFactory
	{
	public:
		GaussianGroupingEvaluatorFactory(int numberOfGroups, int numberOfPoints);

		GaussianGroupingEvaluatorFactory& addDimension(double meanMin, double meanMax, double stdDevMin, double stdDevMax);

		GroupingEvaluator* createEvaluator();
		GroupingEvaluator* createEvaluator(unsigned int seed);

	private:
		const int NUMBER_OF_GROUPS_MIN_VALUE = 1;
		const int NUMBER_OF_POINTS_MIN_VALUE = 1;

		vector<GaussianDistribution>* createGaussianDistributions();
		vector<Point>* createPoints(vector<GaussianDistribution>& gaussianDistributions) const;

		int numberOfGroups;
		int numberOfPoints;

		vector<Dimension> dimensions;
		mt19937 randomEngine;
	};
}

#endif
