#include <random>
#include <stdio.h>
#include <string>

#include "graph/graph.h"
#include "graph/instanceReader.h"
#include "solution/solution.h"
#include "solution/solutionVerifier.h"
#include "utils/seed.h"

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

    // Gera solução
    Solution s(g.getNodeIds());
    // teste
    s.addEdge(4, 3);
    s.addEdge(3, 1);
    s.addEdge(1, 6);
    s.addEdge(6, 2);
    s.addEdge(2, 5);

    // Verfica solução
    std::string error;
    if (!verifySolution(g, s, error)) {
        printf("Solucao invalida: %s\n", error.c_str());
        // caminho de erro
        return 1;
    }

    // Printa a solução no solution.txt
    s.printSolution();

    return 0;
}