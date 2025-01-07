#include "GaussianGroupingEvaluatorFactory.h"

using namespace GroupingChallenge;


GaussianGroupingEvaluatorFactory::GaussianGroupingEvaluatorFactory(const int numberOfGroups, const int numberOfPoints)
	: numberOfGroups(max(numberOfGroups, NUMBER_OF_GROUPS_MIN_VALUE)), numberOfPoints(max(numberOfPoints, NUMBER_OF_GROUPS_MIN_VALUE))
{
}

GaussianGroupingEvaluatorFactory& GaussianGroupingEvaluatorFactory::addDimension(double meanMin, double meanMax, double stdDevMin, double stdDevMax)
{
	dimensions.emplace_back(meanMin, meanMax, stdDevMin, stdDevMax, randomEngine);
	return *this;
}

GroupingEvaluator* GaussianGroupingEvaluatorFactory::createEvaluator()
{
	random_device seedGenerator;
	return createEvaluator(seedGenerator());
}

GroupingEvaluator* GaussianGroupingEvaluatorFactory::createEvaluator(unsigned int seed)
{
	randomEngine.seed(seed);

	const auto gaussianDistributions = createGaussianDistributions();
	const auto points = createPoints(*gaussianDistributions);

	const auto evaluator = new GroupingEvaluator(numberOfGroups, *points);

	delete gaussianDistributions;
	delete points;

	return evaluator;
}

vector<GaussianDistribution>* GaussianGroupingEvaluatorFactory::createGaussianDistributions()
{
	const auto gaussianDistributions = new vector<GaussianDistribution>();
	gaussianDistributions->reserve(dimensions.size());

	for (auto & dimension : dimensions)
	{
		gaussianDistributions->push_back(GaussianDistribution(dimension.generateRandomMean(), dimension.generateRandomStandardDeviation(), randomEngine));
	}

	return gaussianDistributions;
}

vector<Point>* GaussianGroupingEvaluatorFactory::createPoints(vector<GaussianDistribution>& gaussianDistributions) const {
	const auto points = new vector<Point>();
	points->reserve(numberOfPoints);

	for (int i = 0; i < numberOfPoints; i++)
	{
		Point point;

		for (auto & gaussianDistribution : gaussianDistributions)
		{
			point.addCoordinate(gaussianDistribution.generateRandomNumber());
		}

		points->push_back(point);
	}

	return points;
}
