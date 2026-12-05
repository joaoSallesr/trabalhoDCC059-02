#include "graph/instanceReader.h"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>

namespace fs = std::filesystem;

static std::string findInstancePath(const std::string& name) {
    fs::path p(name);
    if (p.has_parent_path())
        return p.string();
    return (fs::path("instances") / p).string();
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