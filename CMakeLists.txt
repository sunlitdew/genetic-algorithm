cmake_minimum_required(VERSION 3.29)
project(TEP_Project)

set(CMAKE_CXX_STANDARD 26)

include_directories(${CMAKE_SOURCE_DIR}/Package)

add_executable(TEP_Project
        Package/GroupingChallenge.cpp
        Package/GaussianGroupingEvaluatorFactory.cpp
        Package/GaussianDistribution.cpp
        Package/Dimension.cpp
        Package/Optimizer.cpp
        Package/Point.cpp
        Package/GroupingEvaluator.cpp
        GeneticAlgorithm/GeneticAlgorithm.cpp
        GeneticAlgorithm/GeneticAlgorithm.h
        GeneticAlgorithm/Constants.h
        SharedPointer/SharedPointer.h
        GeneticAlgorithm/Random.h
        GeneticAlgorithm/Member.h
        GeneticAlgorithm/MemberDefs.h
        GeneticAlgorithm/MemberDefs.h
)
