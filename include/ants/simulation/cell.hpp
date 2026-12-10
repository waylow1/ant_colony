#pragma once
#include "ants/simulation/cell_type.hpp"

#include <stdexcept>

class Cell {
public:
  CellType type() const { return type_; }
  void setType(CellType type) { type_ = type; }

  int food() const { return food_; }
  void setFood(int food) {
    if (food < 0) {
      throw std::invalid_argument("Food quantity cannot be negative");
    }

    food_ = food;
    if (food_ > 0) {
      type_ = CellType::FOOD;
    } else if (type_ == CellType::FOOD) {
      type_ = CellType::EMPTY;
    }
  }

  double pheromones() const { return pheromones_; }
  bool explored() const { return explored_; }
  void setExplored() { explored_ = true; }
  int antCount() const { return antCount_; }

private:
  CellType type_ = CellType::EMPTY;
  int food_ = 0;
  double pheromones_ = 0.0;
  bool explored_ = false;
  int antCount_ = 0;
  // TODO: decide whether a cell should hold the list of its ants.
};
