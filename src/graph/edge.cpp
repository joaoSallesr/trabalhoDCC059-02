#include "graph/edge.h"

Edge::Edge(int source, int destination, double weight)
    : source(source), destination(destination), weight(weight) {}

int Edge::getSource() const {
    return source;
}

int Edge::getDestination() const {
    return destination;
}

double Edge::getWeight() const {
    return weight;
}
