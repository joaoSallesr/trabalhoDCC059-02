#include <stdio.h>

#include "graph/graph.h"
#include "utils.h"

int main() {
    printf("Generating random seed\n");
    generate_seed();

    Graph g1;
    Graph g2(true);
    Graph g3(true, true);
    Graph g4(true, true, true);

    for (int i = 0; i < 10; i++) {
        g1.addNode(i);
        g2.addNode(i, i);
        g3.addNode(i, i);
        g4.addNode(i, i);
    }

    g1.printGraph();
    g2.printGraph();
    g3.printGraph();
    g4.printGraph();

    return 0;
}