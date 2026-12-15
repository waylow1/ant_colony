#pragma once
#include "ants/simulation/cell_type.hpp"

class FoodCell : public CellType {
public:
  FoodCell(int quantity) : quantity_(quantity) {}

  bool canEnter() const override { return true; }
  int capacity() const override { return 12; }
  char symbol() const override { return 'F'; }

  int quantity() const { return quantity_; }

private:
  int quantity_;
};
