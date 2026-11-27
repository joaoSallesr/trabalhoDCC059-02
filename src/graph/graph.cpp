#include "graph.h"

Graph::Graph(bool directed, bool weightedNodes, bool weightedEdges)
    : directed(directed), weightedNodes(weightedNodes), weightedEdges(weightedEdges) {}

void Graph::addNode(int id, double weight) {
    // Check if Node is weighted
    if (!weightedNodes)
        weight = 0.0;

    // Add Node
    nodes.emplace(id, Node(id, weight));
    adjList.try_emplace(id);
}

void Graph::removeNode(int id) {
    // Check if Node exists
    if (nodes.find(id) == nodes.end())
        return;

    // Remove Node
    nodes.erase(id);
    adjList.erase(id);

    // Go through adjList checking every Node
    for (auto i = adjList.begin(); i != adjList.end(); ++i) {
        std::list<Edge>& edges = i->second;

        // Go through this Node edges and check destination
        for (auto edge = edges.begin(); edge != edges.end();) {
            if (edge->getDestination() == id)
                edge = edges.erase(edge); // Erase deleted Node edge
            else
                ++edge;
        }
    }
}

void Graph::addEdge(int source, int destination, double weight) {}
void Graph::removeEdge(int source, int destination) {}

void Graph::printGraph() {}