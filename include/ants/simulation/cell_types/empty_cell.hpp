#pragma once
#include "ants/simulation/cell_type.hpp"

class EmptyCell : public CellType {
public:
  bool canEnter() const override { return true; }
  int capacity() const override { return 12; }
  char symbol() const override { return '.'; }
};
