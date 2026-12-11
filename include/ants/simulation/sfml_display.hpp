#pragma once

#include "ants/simulation/simulation.hpp"

#include <functional>

class SfmlDisplay {
public:
  void run(Simulation &simulation, int maxHours,
           const std::function<void()> &afterTurn) const;
};
