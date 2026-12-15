#pragma once
#include "ants/simulation/cell_type.hpp"

class ObstacleCell : public CellType {
public:
  bool canEnter() const override { return false; }
  int capacity() const override { return 0; }
  char symbol() const override { return '#'; }
};
