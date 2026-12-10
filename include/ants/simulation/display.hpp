#pragma once

#include "ants/simulation/terrain.hpp"

#include <iosfwd>

class Display {
public:
  void render(const Terrain &terrain, std::ostream &output,
              int maxWidth = 76, int maxHeight = 32) const;
};