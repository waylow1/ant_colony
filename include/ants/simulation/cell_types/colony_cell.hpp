#pragma once
#include "ants/simulation/cell_type.hpp"

class ColonyCell : public CellType {
public:
  bool canEnter() const override { return true; }
  int capacity() const override { return 100; }
  char symbol() const override { return 'C'; }
};
