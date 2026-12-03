#include <random>
#include <stdio.h>
#include <string>

#include "algorithms/greedy.h"
#include "graph/graph.h"
#include "graph/instanceReader.h"
#include "solution/solution.h"
#include "solution/solutionVerifier.h"
#include "utils.h"

int main() {
    uint32_t seed = generateSeed();

    printf("Generating random seed\n");
    printf("Seed: %u\n", seed);
    std::mt19937 gen(seed);

    // Gera grafo
    Graph g = readInstance("instance1.txt");
    g.printGraph();
    printf("Vertices: %d, Arestas: %d, Conexo: %s\n", g.getNumNodes(), g.getNumEdges(),
           g.isConnected() ? "sim" : "nao");

    // Gera solução com o algoritmo guloso
    Solution s = greedyAlgorithm(g);

    // Verifica solução
    std::string error;
    if (!verifySolution(g, s, error)) {
        printf("Solucao invalida: %s\n", error.c_str());
        return 1;
    }

    // Printa a solução no solution.txt
    s.printSolution();
    
    printf("Vertices de ramificacao: %d\n", s.getNumBranchNodes());

    return 0;
}