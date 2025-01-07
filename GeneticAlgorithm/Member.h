//
// Created by Emilia on 29.12.2024.
//

#ifndef MEMBER_H
#define MEMBER_H
#define noEvaluation (std::numeric_limits<double>::infinity())
#include <GroupingEvaluator.h>
#include <random>
#include <vector>


struct Member {
    Member(int numberOfGenes, int numberOfGroups, std::mt19937 &randomEngine);
    Member(const Member &other);
    Member(Member &&other) noexcept;
    Member &operator=(const Member &other);
    Member &operator=(Member &&other) noexcept;


    std::pair<Member,Member> cross(Member &otherParent, std::mt19937 &randomEngine);

    void mutate(std::mt19937 &randomEngine);

    std::vector<int> getGenes() const;

    [[nodiscard]] double evaluate(const GroupingChallenge::GroupingEvaluator& evaluator) const {
        return evaluator.evaluate(genes);
    }

private:
    int numberOfGenes;
    std::vector<int> genes;
    std::uniform_int_distribution<> distribution;
};



#endif //MEMBER_H
