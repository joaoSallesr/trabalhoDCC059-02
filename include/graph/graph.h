#pragma once

#include <list>
#include <map>

#include "graph/edge.h"
#include "graph/node.h"

class Graph {
  private:
    bool directed;
    bool weightedNodes;
    bool weightedEdges;

    std::map<int, Node> nodes;
    std::map<int, std::list<Edge>> adjList;

  public:
    Graph(bool directed = false, bool weightedNodes = false, bool weightedEdges = false);

    void addNode(int id, double weight = 0);
    void removeNode(int id);

    void addEdge(int source, int destination, double weight = 0);
    void removeEdge(int source, int destination);

    void printGraph();
    void completeGraph();
};
