#pragma once

#include <random>

#include "graph/graph.h"
#include "solution/solution.h"

// Constrói uma única árvore geradora randomizada.
Solution randomizedConstruction(
    const Graph& g,
    double alpha,
    std::mt19937& gen
);

// Realiza várias construções e retorna a melhor solução.
Solution randomizedGreedyAlgorithm(
    const Graph& g,
    double alpha,
    int numIter,
    std::mt19937& gen
);