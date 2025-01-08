//
// Created by Emilia on 03.01.2025.
//
#include "Member.h"

#include "Constants.h"
#include "Random.h"

Member::Member(const int numberOfGenes, const int numberOfGroups) :
  numberOfGenes(numberOfGenes), distribution(std::uniform_int_distribution<>(1,numberOfGroups)) {
    genes.reserve(numberOfGenes);
    for (int i = 0; i < numberOfGenes; i++) {
        genes.push_back(distribution(Random::generator));
    }
}

Member::Member(const Member &other) {
    numberOfGenes = other.numberOfGenes;
    distribution = other.distribution;
    genes = other.genes;
}

Member::Member(Member &&other) noexcept {
    numberOfGenes = other.numberOfGenes;
    distribution = other.distribution;
    genes = std::move(other.genes);
}

Member& Member::operator=(const Member &other) = default;

Member &Member::operator=(Member &&other) noexcept {
    numberOfGenes = other.numberOfGenes;
    distribution = other.distribution;
    genes = std::move(other.genes);
    return *this;
}


std::pair<Member,Member> Member::cross(Member &otherParent) {
    Member child1 = *this;
    Member child2 = otherParent;
    if (this->numberOfGenes > otherParent.numberOfGenes) {
        return otherParent.cross(*this);
    }
    const int swapPoint = std::uniform_int_distribution<>(1, numberOfGenes - 1)(Random::generator);
    for (int i = swapPoint; i < numberOfGenes; ++i) {
        std::swap(child1.genes[i], child2.genes[i]);
    }
    return std::make_pair(child1, child2);
}

void Member::mutate() {
    std::uniform_real_distribution chanceDistribution(0.0, 1.0);
    for (int i = 0; i < numberOfGenes; i++) {
        if (chanceDistribution(Random::generator) < mutationRate) {
            genes[i] = distribution(Random::generator);
        }
    }
}

std::vector<int> Member::getGenes() const {
    return genes;
}