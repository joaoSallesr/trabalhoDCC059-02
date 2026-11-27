#include <stdio.h>

#include "graph.h"
#include "utils.h"

int main() {
    printf("Hello World!\n");

    printf("Generating random seed\n");
    generate_seed();

    Graph g1;
    Graph g2(true);

    return 0;
}