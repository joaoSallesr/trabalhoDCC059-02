#pragma once

class Edge {
  private:
    int source;
    int destination;
    double weight;

  public:
    Edge(int source, int destination, double weight = 0.0);

    int getSource() const;
    int getDestination() const;
    double getWeight() const;
};