#include "solution/solutionVerifier.h"

static bool verifyConectivity(const Graph& g, const Solution& s) {}

static bool verifySpanningTree(const Graph& g, const Solution& s) {
    // Verifica se todos os nós e arestas estão presentes no grafo original
    for (const Edge& e : s.getEdges()) {
        if (!g.hasNode(e.getSource()) || !g.hasNode(e.getDestination()))
            return false;
        if (!g.hasEdge(e.getSource(), e.getDestination()))
            return false;
    }

    // Verifica se tem (n - 1) arestas
    if (s.getEdges().size() != (g.getNumNodes() - 1))
        return false;

    return true;
}

static bool verifyNumBranchNodes(const Graph& g, const Solution& s) {}

bool verifySolution(const Graph& g, const Solution& s) {
    // Verifica se a solução é conexa
    if (!verifyConectivity(g, s))
        return false;

    // Verifica se a solução é uma árvore geradora
    if (!verifySpanningTree(g, s))
        return false;

    // Verifica se o número de ramificações está correto
    if (!verifyNumBranchNodes(g, s))
        return false;

    return true;
}