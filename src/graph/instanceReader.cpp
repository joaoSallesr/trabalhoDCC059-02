#include "graph/instanceReader.h"

#include <fstream>
#include <stdexcept>
#include <string>

static std::string findInstancePath(const std::string& name) {
    if (name.find('/') != std::string::npos || name.find('\\') != std::string::npos)
        return name;
    return "instances/" + name;
}

Graph readInstance(const std::string& name) {
    std::string path = findInstancePath(name);
    std::ifstream f(path);

    if (!f.is_open())
        throw std::runtime_error("Não foi possível abrir " + path);

    // Números de nós, número de arestas
    int n, m;
    f >> n >> m;

    // Cria o grafo com 'n' nós
    Graph g(false, false, false);
    for (int i = 0; i < n; i++)
        g.addNode(i);

    // Aresta: origem, destino
    int u, v;

    // Adiciona 'm' arestas ao grafo
    for (int i = 0; i < m; i++) {
        f >> u >> v;
        g.addEdge(u, v);
    }

    f.close();

    return g;
}