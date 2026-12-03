#include "solution/solution.h"

#include <fstream>
#include <iostream>
#include <stdexcept>

Solution::Solution(const std::vector<int>& nodeIds) : numBranchNodes(0) {
    for (int id : nodeIds)
        nodesDegree[id] = 0;
}

void Solution::addEdge(int u, int v) {
    edges.emplace_back(u, v);

    // Atualiza o grau dos nós e o número de ramificações
    for (int x : {u, v}) {
        nodesDegree[x]++;
        if (nodesDegree[x] == 3)
            numBranchNodes++;
    }
}

int Solution::getNumBranchNodes() const {
    return numBranchNodes;
}

const std::vector<Edge>& Solution::getEdges() const {
    return edges;
}

int Solution::getDegree(int id) const {
    return nodesDegree.at(id);
}

void Solution::printSolution() const {
    std::ofstream f("solution.txt");

    if (!f.is_open())
        throw std::runtime_error("Não foi possível abrir solution.txt");

    for (const Edge& e : getEdges()) {
        f << e.getSource() << " " << e.getDestination() << "\n";
    }

    f.close();
}