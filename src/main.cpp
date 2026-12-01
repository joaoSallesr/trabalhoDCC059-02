#include <stdio.h>

#include "graph/graph.h"
#include "utils.h"

int main() {
    printf("Generating random seed\n");
    printf("Seed: %u\n", generate_seed());

    Graph g1;
    Graph g2(true);
    Graph g3(true, true);
    Graph g4(true, true, true);

    for (int i = 0; i < 4; i++) {
        g1.addNode(i);
        g2.addNode(i, i);
        g3.addNode(i, i);
        g4.addNode(i, i);
    }

    g1.completeGraph();
    g2.completeGraph();
    g3.completeGraph();
    g4.completeGraph();

    g1.printGraph();
    g2.printGraph();
    g3.printGraph();
    g4.printGraph();

    g1.removeEdge(0, 2);
    printf("Depois de remover a aresta 0-2:\n");
    g1.printGraph();

    return 0;
}