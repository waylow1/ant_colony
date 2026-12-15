#pragma once
#include "ants/constants.hpp"
#include "ants/simulation/cell.hpp"
#include "ants/simulation/position.hpp"

#include <vector>

struct TerrainParameters {
  int width = Constants::terrainWidth;
  int height = Constants::terrainHeight;
};

class Terrain {
public:
  Terrain(const TerrainParameters &parameters = TerrainParameters());

  int width() const { return width_; }
  int height() const { return height_; }
  Position center() const;

  bool inBounds(Position position) const;
  Cell &cell(Position position);
  const Cell &cell(Position position) const;

  void generate();
  void evaporateAndDiffusePheromones();

  int colonyCells() const;
  void growColony(int cells);

private:
  int width_;
  int height_;
  std::vector<std::vector<Cell>> cells_; // cells_[y][x]
};
