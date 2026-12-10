#pragma once

#include "ants/simulation/position.hpp"

#include <vector>

class MovingBehavior {
public:
  virtual ~MovingBehavior() = default;
  virtual void move(Position &position, std::vector<Position> &memory,
                    Position destination) const = 0;
};
