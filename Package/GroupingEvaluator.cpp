#include "GroupingEvaluator.h"

#include <iostream>

using namespace GroupingChallenge;

GroupingEvaluator::GroupingEvaluator(const int numberOfGroups, const vector<Point>& points)
	: numberOfGroups(numberOfGroups)
{
	distances = vector<vector<double>>(points.size());
	for (int i = 0; i < points.size(); i++) {
		distances[i] = vector<double>(points.size());
		for (int j = 0; j < points.size(); j++) {
			distances[i][j] = points[i].calculateDistance(points[j]);
		}
	}
}

double GroupingEvaluator::evaluate(const int* solution) const
{
	bool error = !solution || distances.empty();
	double distanceSum = 0;

	for (size_t i = 0; i + 1 < distances.size() && !error; i++)
	{
		if (solution[i] >= getLowerBound() && solution[i] <= getUpperBound())
		{
			for (size_t j = i + 1; j < distances.size(); j++)
			{
				if (solution[i] == solution[j])
				{
					if (const double distance = distances[i][j]; distance >= 0)
					{
						distanceSum += 2.0 * distance;
					}
					else
					{
						error = true;
					}
				}
			}
		}
		else
		{
			error = true;
		}
	}

	if (error)
	{
		return WRONG_VALUE;
	}

	return distanceSum;
}

double GroupingEvaluator::evaluate(const vector<int>* solution) const
{
	if (!solution)
	{
		return WRONG_VALUE;
	}

	return evaluate(*solution);
}

double GroupingEvaluator::evaluate(const vector<int>& solution) const
{
	if (solution.size() != distances.size())
	{
		return WRONG_VALUE;
	}

	return evaluate(solution.data());
}
