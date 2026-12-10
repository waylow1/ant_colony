#pragma once

#include "ants/simulation/terrain.hpp"

#include <iosfwd>
#include <vector>

struct DisplayAnt {
  Position position;
  char symbol;
};

class Display {
public:
  void render(const Terrain &terrain, std::ostream &output,
              int maxWidth = 76, int maxHeight = 32,
              const std::vector<DisplayAnt> &ants = {}) const;
};