#include "algorithms/greedy.h"

#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace{

    struct candidateEdge{
        int u;              //vertice já presente em T
        int v;              //vertice ainda não presente em T
        int priority;       // 0: degT(u) < 2 | 1: degT(u) >= 3 | 2: degT(u) == 2
        int degGV;          // grau de v no grafo original G
        int outsideDegU;    // quantos vizinhos de u ainda estao fora de T
    };

    bool isBetterCandidate(const candidateEdge& a, const candidateEdge& b){
        if(a.priority != b.priority){
            return a.priority < b.priority;
        }

        if(a.priority == 2){ //Cria ramificações em U: prefere U com mais vizinhos fora de T
            if(a.outsideDegU != b.outsideDegU){
                return a.outsideDegU > b.outsideDegU;
            }
        } else {
            if(a.degGV != b.degGV){ //Custo 0 de ramuficações: prefere V mais restritivo, com menor grau em G
                return a.degGV < b.degGV;
            }
        }

        if(a.u != b.u){ //Se ainda empatar, prefere U com menor id
            return a.u < b.u;
        }
    }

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
}

Solution greedyAlgorithm(const Graph& g) {
    std::vector<int> nodeIds = g.getNodeIds();
    Solution solution(nodeIds);

    int n = g.getNumNodes();
    if(n <=1 || !g.isConnected()){
        return solution;
    }

    std::unordered_map<int, int> outsideDeg;
    outsideDeg.reserve(nodeIds.size());
    for (int id : nodeIds){
        outsideDeg[id] = g.getDegree(id);
    }

    std::unordered_set<int> inTree;
    inTree.reserve(nodeIds.size());
    std::vector<int> inTreeNodes;
    inTreeNodes.reserve(nodeIds.size());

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

        std::vector<candidateEdge> candidates;
        while(static_cast<int> (inTree.size()) < n) {
        candidates.clear();

        for (int u : inTreeNodes) {
            if (outsideDeg[u] == 0)
                continue;

            int degU = solution.getDegree(u);
            int priority = (degU < 2) ? 0 : (degU >= 3 ? 1 : 2);

            for (const Edge& edge : g.getNeighbors(u)) {
                int v = edge.getDestination();
                if (inTree.count(v) == 0) {
                    candidates.push_back({u, v, priority, g.getDegree(v), outsideDeg[u]});
                }
            }
    }

    if (candidates.empty())
            break;

        // No guloso puro, escolhe sempre a melhor candidata
        auto best = std::min_element(candidates.begin(), candidates.end(), isBetterCandidate);

        solution.addEdge(best->u, best->v);
        markInTree(best->v);
    }

    return solution;
}