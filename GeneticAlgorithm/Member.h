//
// Created by Emilia on 29.12.2024.
//

#ifndef MEMBER_H
#define MEMBER_H
#define noEvaluation (std::numeric_limits<double>::infinity())
#include <functional>

#include "GroupingEvaluator.h"
#include <random>
#include <vector>

#include "Random.h"


template <typename mutateStrategy, typename crossStrategy>
struct Member {
    Member(int numberOfGenes, int numberOfGroups);
    template <typename otherMutate, typename otherCross>
    Member(const Member<otherMutate,otherCross> &other);

    template <typename otherMutate, typename otherCross>
    Member(Member<otherMutate,otherCross> &&other) noexcept;

    template <typename otherMutate, typename otherCross>
    Member &operator=(const Member<otherMutate,otherCross> &other);

    template <typename otherMutate, typename otherCross>
    Member &operator=(Member<otherMutate,otherCross> &&other) noexcept;


    std::pair<Member,Member> cross(Member &otherParent) {return crossStrategy()(*this, otherParent);};

    void mutate() { mutateStrategy()(this->genes, geneDistribution);}

    [[nodiscard]] std::vector<int>& getSolution();

    [[nodiscard]] double evaluate(const GroupingChallenge::GroupingEvaluator& evaluator) const {
        return evaluator.evaluate(genes);
    }

private:
    int numberOfGenes;
    std::vector<int> genes;
    std::uniform_int_distribution<> geneDistribution;
};




template <typename mutateStrategy, typename crossStrategy>
Member<mutateStrategy,crossStrategy>::Member(const int numberOfGenes, const int numberOfGroups) :
  numberOfGenes(numberOfGenes), geneDistribution(std::uniform_int_distribution<>(1,numberOfGroups)) {
    genes.reserve(numberOfGenes);
    for (int i = 0; i < numberOfGenes; i++) {
        genes.push_back(Random::randomInt(geneDistribution));
    }
}

template <typename mutateStrategy, typename crossStrategy>
template <typename otherMutate, typename otherCross>
Member<mutateStrategy,crossStrategy>::Member(const Member<otherMutate,otherCross> &other) {
    numberOfGenes = other.numberOfGenes;
    geneDistribution = other.geneDistribution;
    genes = other.genes;
}

template <typename mutateStrategy, typename crossStrategy>
template <typename otherMutate, typename otherCross>
Member<mutateStrategy,crossStrategy>::Member(Member<otherMutate,otherCross> &&other) noexcept {
    numberOfGenes = other.numberOfGenes;
    geneDistribution = other.geneDistribution;
    genes = std::move(other.genes);
}

template <typename mutateStrategy, typename crossStrategy>
template <typename otherMutate, typename otherCross>
auto Member<mutateStrategy,crossStrategy>::operator=(const Member<otherMutate,otherCross> &other) -> Member& {
    numberOfGenes = other.numberOfGenes;
    geneDistribution = other.geneDistribution;
    genes = other.genes;
}

template <typename mutateStrategy, typename crossStrategy>
template <typename otherMutate, typename otherCross>
auto Member<mutateStrategy,crossStrategy>::operator=(Member<otherMutate,otherCross> &&other) noexcept -> Member& {
    numberOfGenes = other.numberOfGenes;
    geneDistribution = other.geneDistribution;
    genes = std::move(other.genes);
    return *this;
}

template <typename mutateStrategy, typename crossStrategy>
std::vector<int>& Member<mutateStrategy, crossStrategy>::getSolution() {
    return genes;
}



#endif //MEMBER_H
