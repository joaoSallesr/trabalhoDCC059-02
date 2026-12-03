#include "solution/solutionVerifier.h"

#include <functional>
#include <map>
#include <string>

static bool verifySpanningTree(const Graph& g, const Solution& s, std::string& error) {
    if (g.getNumNodes() == 0) {
        error = "Grafo vazio";
        return false;
    }

    // Verifica se tem (n - 1) arestas
    if (s.getEdges().size() != static_cast<size_t>(g.getNumNodes() - 1)) {
        error = "Solução apresenta número de arestas diferente de (n - 1)";
        return false;
    }

    // Verifica se todos os nós e arestas estão presentes no grafo original
    for (const Edge& e : s.getEdges()) {
        if (!g.hasNode(e.getSource()) || !g.hasNode(e.getDestination())) {
            error = "Solução apresenta nó inexistente no grafo original";
            return false;
        }
        if (!g.hasEdge(e.getSource(), e.getDestination())) {
            error = "Solução apresenta aresta diferente do grafo original";
            return false;
        }
    }

    return true;
}

static bool verifyConnectivity(const Graph& g, const Solution& s, std::string& error) {
    std::map<int, int> parent;
    for (int id : g.getNodeIds())
        parent[id] = id;

    std::function<int(int)> find = [&](int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    };

    int components = g.getNumNodes();
    for (const Edge& e : s.getEdges()) {
        int a = find(e.getSource());
        int b = find(e.getDestination());

        // Verifica ciclo
        if (a == b) {
            error = "Solução apresenta um ciclo";
            return false;
        }

        parent[a] = b;
        components--;
    }

    if (components != 1) {
        error = "Solução não é conexa";
        return false;
    }

    return true;
}

static bool verifyNumBranchNodes(const Graph& g, const Solution& s, std::string& error) {
    // Reconstroi a estrutura de graus
    std::map<int, int> degree;
    for (int id : g.getNodeIds())
        degree[id] = 0;

    // Recalcula os graus da solução
    for (const Edge& e : s.getEdges()) {
        degree[e.getSource()]++;
        degree[e.getDestination()]++;
    }

    // Recalcula a quantidade de nós com grau maior que 2
    int numBranchNodes = 0;
    for (const auto& entry : degree)
        if (entry.second > 2)
            numBranchNodes++;

    if (numBranchNodes != s.getNumBranchNodes()) {
        error = "Solução apresenta número de ramificações incorreto";
        return false;
    }

    return true;
}

bool verifySolution(const Graph& g, const Solution& s, std::string& error) {
    // Verifica se a solução é uma árvore geradora
    if (!verifySpanningTree(g, s, error))
        return false;

    // Verifica se a solução é conexa
    if (!verifyConnectivity(g, s, error))
        return false;

    // Verifica se o número de ramificações está correto
    if (!verifyNumBranchNodes(g, s, error))
        return false;

    return true;
}