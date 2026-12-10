#pragma once
#include "ants/simulation/cell.hpp"
#include "ants/simulation/parameters.hpp"
#include "ants/simulation/position.hpp"

#include <random>
#include <vector>

class Terrain {
public:
  Terrain(const TerrainParameters &parameters = TerrainParameters());

  int width() const { return width_; }
  int height() const { return height_; }
  Position center() const;

  bool inBounds(Position position) const;
  Cell &cell(Position position);
  const Cell &cell(Position position) const;

  void generate(std::mt19937 &random);
  void evaporateAndDiffusePheromones();

private:
  int width_;
  int height_;
  std::vector<std::vector<Cell>> cells_; // cells_[y][x]
};
