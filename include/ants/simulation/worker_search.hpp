#pragma once

#include "ants/simulation/position.hpp"
#include "ants/simulation/terrain.hpp"

#include <vector>

Position chooseSearchStep(const Terrain &terrain, Position position,
                          Position direction,
                          const std::vector<Position> &candidates,
                          const std::vector<Position> &visited = {});
