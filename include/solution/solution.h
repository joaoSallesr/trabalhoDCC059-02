#pragma once

#include <map>
#include <vector>

#include "graph/edge.h"

class Solution {
  private:
    int numBranchNodes;
    std::vector<Edge> edges;
    std::map<int, int> nodesDegree;

  public:
    Solution(const std::vector<int>& nodeIds);

    void addEdge(int u, int v);
    const std::vector<Edge>& getEdges() const;
    int getNumBranchNodes() const;
    int getDegree(int id) const;
    void printSolution() const;
};