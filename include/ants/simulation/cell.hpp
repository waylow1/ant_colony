#pragma once
#include "ants/simulation/cell_type.hpp"

class Cell {
public:
  CellType type() const { return type_; }
  void setType(CellType type) { type_ = type; }

  int food() const { return food_; }
  double pheromones() const { return pheromones_; }
  bool explored() const { return explored_; }
  int antCount() const { return antCount_; }

private:
  CellType type_ = CellType::EMPTY;
  int food_ = 0;
  double pheromones_ = 0.0;
  bool explored_ = false;
  int antCount_ = 0;
  // TODO: decide whether a cell should hold the list of its ants.
};
