#pragma once

class Node {
  private:
    int id;
    double weight;

  public:
    Node(int id, double weight = 0.0);

    int getId(void) const;
    void setWeight(double weight);
    double getWeight(void) const;
};