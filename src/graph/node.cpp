#include "graph/node.h"

Node::Node(int id, double weight) : id(id), weight(weight) {}

int Node::getId() const {
    return id;
}

void Node::setWeight(double weight) {
    this->weight = weight;
}

double Node::getWeight() const {
    return weight;
}