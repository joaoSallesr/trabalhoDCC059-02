#include "graph/graph.h"

#include <stdio.h>

#include <algorithm>
#include <queue>
#include <set>

Graph::Graph(bool directed, bool weightedNodes, bool weightedEdges)
    : directed(directed), weightedNodes(weightedNodes), weightedEdges(weightedEdges) {}

void Graph::addNode(int id, double weight) {
    // Verifica se o nó tem peso
    if (!weightedNodes)
        weight = 0.0;

    // Adiciona nó
    nodes.emplace(id, Node(id, weight));
    adjList.try_emplace(id);
}

void Graph::removeNode(int id) {
    // Verifica se o nó existe
    if (nodes.find(id) == nodes.end())
        return;

    // Remove nó
    nodes.erase(id);
    adjList.erase(id);

    // Percorre adjList removendo todas as arestas que apontam para nós deletados
    for (auto& entry : adjList)
        entry.second.remove_if([id](const Edge& edge) { return edge.getDestination() == id; });
}

void Graph::addEdge(int source, int destination, double weight) {
    // Ignora self-loop
    if (source == destination)
        return;

    // Verifica se ambos os nós existem
    if (!hasNode(source) || !hasNode(destination))
        return;

    // Ignora arestas repetidas
    if (hasEdge(source, destination))
        return;

    // Verifica se a aresta tem peso
    if (!weightedEdges)
        weight = 0.0;

    // Adiciona aresta à adjList de ambos os nós (caso seja direcionado)
    adjList[source].emplace_back(source, destination, weight);

    if (!directed)
        adjList[destination].emplace_back(destination, source, weight);
}

void Graph::removeEdge(int source, int destination) {
    // Remove aresta: origem -> destino
    auto src = adjList.find(source);
    if (src != adjList.end())
        src->second.remove_if(
            [destination](const Edge& edge) { return edge.getDestination() == destination; });

    // Se não direcionado, remove aresta: destino -> origem
    if (!directed) {
        auto dst = adjList.find(destination);
        if (dst != adjList.end())
            dst->second.remove_if(
                [source](const Edge& edge) { return edge.getDestination() == source; });
    }
}

bool Graph::isDirected() const {
    return directed;
}

bool Graph::hasNode(int id) const {
    return nodes.find(id) != nodes.end();
}

bool Graph::hasEdge(int source, int destination) const {
    auto src = adjList.find(source);
    if (src == adjList.end())
        return false;

    for (const Edge& edge : src->second)
        if (edge.getDestination() == destination)
            return true;

    return false;
}

int Graph::getNumNodes() const {
    return static_cast<int>(nodes.size());
}

int Graph::getNumEdges() const {
    size_t total = 0;
    for (const auto& entry : adjList)
        total += entry.second.size();

    // Arestas não direcionadas são armazenadas duas vezes
    return static_cast<int>(directed ? total : total / 2);
}

int Graph::getDegree(int id) const {
    auto it = adjList.find(id);
    return it == adjList.end() ? 0 : static_cast<int>(it->second.size());
}

std::vector<int> Graph::getNodeIds() const {
    std::vector<int> ids;
    ids.reserve(nodes.size());
    for (const auto& entry : nodes)
        ids.push_back(entry.first);
    return ids;
}

const std::list<Edge>& Graph::getNeighbors(int id) const {
    static const std::list<Edge> empty;
    auto it = adjList.find(id);
    return it == adjList.end() ? empty : it->second;
}

bool Graph::isConnected() const {
    if (nodes.empty())
        return true;

    std::set<int> visited;
    std::queue<int> pending;

    int first = nodes.begin()->first;
    visited.insert(first);
    pending.push(first);

    while (!pending.empty()) {
        int current = pending.front();
        pending.pop();

        for (const Edge& edge : getNeighbors(current)) {
            if (visited.insert(edge.getDestination()).second)
                pending.push(edge.getDestination());
        }
    }

    return visited.size() == nodes.size();
}

void Graph::printGraph() const {
    if (nodes.empty()) {
        printf("Empty Graph\n");
        return;
    }

    if (directed)
        printf("Directed Graph:\n");
    else
        printf("Undirected Graph:\n");

    for (const auto& entry : adjList) {
        const Node& node = nodes.at(entry.first);

        if (weightedNodes)
            printf("%d(%.2f): ", node.getId(), node.getWeight());
        else
            printf("%d: ", node.getId());

        // Percorre arestas do nó e printa destino
        for (const Edge& edge : entry.second) {
            if (weightedEdges)
                printf("%d(%.2f) -> ", edge.getDestination(), edge.getWeight());
            else
                printf("%d -> ", edge.getDestination());
        }

        printf("NULL\n");
    }
}

void Graph::completeGraph() {
    std::vector<int> ids = getNodeIds();

    for (size_t i = 0; i < ids.size(); i++)
        for (size_t j = i + 1; j < ids.size(); j++)
            addEdge(ids[i], ids[j]);
}