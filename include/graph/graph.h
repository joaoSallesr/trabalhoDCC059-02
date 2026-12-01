#pragma once

#include <list>
#include <map>
#include <vector>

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

    // Construction
    void addNode(int id, double weight = 0);
    void removeNode(int id);

    void addEdge(int source, int destination, double weight = 0);
    void removeEdge(int source, int destination);

    // Queries
    bool isDirected() const;
    bool hasNode(int id) const;
    bool hasEdge(int source, int destination) const;
    int getNumNodes() const;
    int getNumEdges() const;
    int getDegree(int id) const;
    std::vector<int> getNodeIds() const;
    const std::list<Edge>& getNeighbors(int id) const;
    bool isConnected() const;

    // Output / helpers
    void printGraph() const;
    void completeGraph();
};