#include "algorithms/randomizedGreedy.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

struct candidateEdge {
    int u;
    int v;
    int priority;
    int degGV;
    int outsideDegU;
};

// Compara as arestas seguindo os critérios do guloso
bool isBetterCandidate(const candidateEdge& a, const candidateEdge& b) {
    if (a.priority != b.priority) {
        return a.priority < b.priority;
    }

    if (a.priority == 2) {
        if (a.outsideDegU != b.outsideDegU) {
            return a.outsideDegU > b.outsideDegU;
        }
    } else {
        if (a.degGV != b.degGV) {
            return a.degGV < b.degGV;
        }
    }

    if (a.u != b.u) {
        return a.u < b.u;
    }

    return a.v < b.v;
}

// Escolhe o vértice inicial de menor grau no grafo
int chooseStartNode(const Graph& g, const std::vector<int>& nodeIds) {
    int bestNode = nodeIds[0];
    int minDegree = g.getDegree(bestNode);

    for (size_t i = 1; i < nodeIds.size(); i++) {
        int id = nodeIds[i];
        int deg = g.getDegree(id);

        if (deg < minDegree || (deg == minDegree && id < bestNode)) {
            minDegree = deg;
            bestNode = id;
        }
    }

    return bestNode;
}

} // namespace

// Constrói uma única árvore geradora randomizada
Solution randomizedConstruction(const Graph& g, double alpha, std::mt19937& gen) {
    if (!std::isfinite(alpha) || alpha < 0 || alpha > 1) {
        throw std::invalid_argument("Alpha invalido");
    }

    std::vector<int> nodeIds = g.getNodeIds();
    Solution solution(nodeIds);

    int n = g.getNumNodes();

    if (n == 0 || g.isDirected() || !g.isConnected()) {
        throw std::invalid_argument("Grafo invalido");
    }

    if (n == 1) {
        return solution;
    }

    // Quantidade de vizinhos de cada vértice fora da árvore
    std::unordered_map<int, int> outsideDeg;
    outsideDeg.reserve(nodeIds.size());

    for (int id : nodeIds) {
        outsideDeg[id] = g.getDegree(id);
    }

    std::unordered_set<int> inTree;
    inTree.reserve(nodeIds.size());

    std::vector<int> inTreeNodes;
    inTreeNodes.reserve(nodeIds.size());

    // Insere um vértice na árvore e atualiza os graus externos
    auto markInTree = [&](int node) {
        inTree.insert(node);
        inTreeNodes.push_back(node);

        for (const Edge& edge : g.getNeighbors(node)) {
            outsideDeg[edge.getDestination()]--;
        }
    };

    int startNode = chooseStartNode(g, nodeIds);
    markInTree(startNode);

    std::vector<candidateEdge> candidates;

    while (static_cast<int>(inTree.size()) < n) {
        candidates.clear();

        // Constrói a lista de candidatos (LC)
        for (int u : inTreeNodes) {
            if (outsideDeg[u] == 0) {
                continue;
            }

            int degU = solution.getDegree(u);
            int priority = (degU < 2) ? 0 : (degU >= 3 ? 1 : 2);

            for (const Edge& edge : g.getNeighbors(u)) {
                int v = edge.getDestination();

                if (inTree.count(v) == 0) {
                    candidates.push_back({u, v, priority, g.getDegree(v), outsideDeg[u]});
                }
            }
        }

        if (candidates.empty()) {
            throw std::runtime_error("Arvore incompleta");
        }

        // Ordena os candidatos pelo critério guloso
        std::sort(candidates.begin(), candidates.end(), isBetterCandidate);

        // Conta os candidatos da melhor prioridade (mesmo custo em ramificações),
        // para que o sorteio nunca escolha uma aresta pior que a melhor disponível
        int bestClassSize = 0;
        while (bestClassSize < static_cast<int>(candidates.size()) &&
               candidates[bestClassSize].priority == candidates[0].priority)
            bestClassSize++;

        // Calcula o tamanho da lista restrita de candidatos (LRC) dentro dessa prioridade
        int k = std::max(1, static_cast<int>(std::ceil(alpha * bestClassSize)));

        // Sorteia uma aresta entre os k primeiros candidatos
        std::uniform_int_distribution<int> dist(0, k - 1);
        const candidateEdge& selected = candidates[dist(gen)];

        solution.addEdge(selected.u, selected.v);
        markInTree(selected.v);
    }

    return solution;
}

// Repete a construção e retorna a melhor solução encontrada
Solution randomizedGreedyAlgorithm(const Graph& g, double alpha, int numIter, std::mt19937& gen) {
    if (numIter <= 0) {
        throw std::invalid_argument("Numero de iteracoes invalido");
    }

    Solution best = randomizedConstruction(g, alpha, gen);

    for (int i = 1; i < numIter; i++) {
        Solution current = randomizedConstruction(g, alpha, gen);

        if (current.getNumBranchNodes() < best.getNumBranchNodes()) {
            best = current;
        }
    }

    return best;
}