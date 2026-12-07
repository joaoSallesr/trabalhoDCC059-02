#pragma once

#include <random>
#include <vector>

#include "graph/graph.h"
#include "solution/solution.h"

// Resultado do GRASP reativo: melhor solução e estatísticas do aprendizado dos alphas.
struct ReactiveResult {
    Solution best;
    double bestAlpha;
    double meanValue;                       // média do nº de ramificações em todas as iterações
    std::vector<double> alphas;             // valores de alpha usados
    std::vector<double> finalProbabilities; // probabilidade final de cada alpha
    std::vector<double> meanValuePerAlpha;  // média de ramificações obtida com cada alpha
    std::vector<int> timesUsed;             // quantas vezes cada alpha foi sorteado

    explicit ReactiveResult(const Solution& solution)
        : best(solution), bestAlpha(0.0), meanValue(0.0) {}
};

// GRASP reativo: a cada 'blockSize' iterações as probabilidades dos alphas são atualizadas
// com base na qualidade média das soluções obtidas com cada um.
ReactiveResult reactiveGreedyAlgorithm(const Graph& g, const std::vector<double>& alphas,
                                       int numIter, int blockSize, std::mt19937& gen);
