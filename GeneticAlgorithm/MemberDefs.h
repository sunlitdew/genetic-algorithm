//
// Created by Emilia on 19.01.2025.
//

#ifndef MEMBERDEFS_H
#define MEMBERDEFS_H
#include "Constants.h"
#include "Member.h"



struct SimpleMutate;
struct SimpleCross;
using SimpleMember = Member<SimpleMutate, SimpleCross>;

struct DoNothingMutate;
struct DoNothingCross;
using DoNothingMember = Member<DoNothingMutate, DoNothingCross>;



struct SimpleMutate {
    void operator()(vector<int> &genes, const uniform_int_distribution<> geneDistribution) const {
        for (int & gene : genes) {
            if (Random::probabilityCheck(mutationRate)) {
                gene = Random::randomInt(geneDistribution);
            }
        }
    }
};

struct SimpleCross {
    auto operator()
    (auto &firstParent, auto &otherParent) const {
        Member<SimpleMutate,SimpleCross> child1 = firstParent;
        Member<SimpleMutate,SimpleCross> child2 = otherParent;
        const int firstSize = firstParent.getGenes().size();
        const int secondSize = otherParent.getGenes().size();
        auto firstGenes = child1.getGenes();
        auto secondGenes = child2.getGenes();
        if (firstSize > secondSize) {
            return otherParent.cross(firstParent);
        }
        const int swapPoint = Random::randomInt(1, firstSize - 1);
        for (int i = swapPoint; i < firstSize; ++i) {
            std::swap(firstGenes[i], secondGenes[i]);
        }
        child1.mutate();
        child2.mutate();
        return std::make_pair(child1, child2);
    }
};

struct DoNothingMutate {
    void operator()(vector<int> &genes) const {}
};

struct DoNothingCross {
    auto operator()
    (auto &firstParent, auto &otherParent) const {
        return std::make_pair(firstParent, otherParent);
    }
};



#endif //MEMBERDEFS_H
