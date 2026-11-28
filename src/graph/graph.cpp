#include "graph/graph.h"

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
    for (auto node = adjList.begin(); node != adjList.end(); ++node) {
        std::list<Edge>& edges = node->second;

        // Go through this Node edges and check destination
        for (auto edge = edges.begin(); edge != edges.end();) {
            if (edge->getDestination() == id)
                edge = edges.erase(edge); // Erase deleted Node edge
            else
                ++edge;
        }
    }
}

void Graph::addEdge(int source, int destination, double weight) {
    if (source == destination)
        return;

    // Check if both Nodes exist
    if (nodes.find(source) == nodes.end() || nodes.find(destination) == nodes.end())
        return;

    // Check if Edge is weighted
    if (!weightedEdges)
        weight = 0.0;

    // Add Edge to both Nodes
    adjList[source].emplace_back(source, destination, weight);

    if (!directed)
        adjList[destination].emplace_back(destination, source, weight);
}

void Graph::removeEdge(int source, int destination) {
    // Check if Source Node exists
    if (adjList.find(source) == adjList.end())
        return;

    // Remove Edge: Source -> Destination
    for (auto edge = adjList[source].begin(); edge != adjList[source].end(); ++edge) {
        if (edge->getDestination() == destination)
            edge = adjList[source].erase(edge);
        else
            edge++;
    }

    // If not directed Graph, remove Edge: Destination -> Source
    if (!directed) {
        for (auto edge = adjList[destination].begin(); edge != adjList[destination].end(); ++edge) {
            if (edge->getDestination() == source)
                edge = adjList[destination].erase(edge);
            else
                edge++;
        }
    }
}

void Graph::printGraph() {
    if (nodes.empty()) {
        printf("Empty Graph\n");
        return;
    }

    if (directed)
        printf("Directed Graph:\n");
    else
        printf("Undirected Graph:\n");

    for (size_t node = 0; node < adjList.size(); node++) {
        if (weightedNodes)
            printf("%d(%.2f): ", nodes[node].getId(), nodes[node].getWeight());
        else
            printf("%d: ", nodes[node].getId());

        // Go through this Node edges and check destination
        for (auto edge = adjList[node].begin(); edge != adjList[node].end(); ++edge) {
            if (weightedEdges)
                printf("%d(%.2f) -> ", edge->getDestination(), edge->getWeight());
            else
                printf("%d -> ", edge->getDestination());
        }

        printf("NULL\n");
    }
}

void Graph::completeGraph() {
    for (size_t source = 0; source < adjList.size(); source++)
        for (size_t destination = source + 1; destination < adjList.size(); destination++)
            addEdge(source, destination);
}