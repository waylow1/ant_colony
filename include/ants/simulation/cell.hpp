#pragma once
#include "ants/simulation/cell_type.hpp"

class Cell {
public:
  Cell(int x, int y, CellType type)
      : x(x), y(y), type(type), food(0), pheromones(0.0), explored(false),
        antCount(0) {}

private:
  int x;
  int y;
  CellType type;
  int food;
  double pheromones;
  bool explored;
  int antCount;
  // à voir si on met pas une liste de ant ici
};