#include "ants/simulation/terrain.hpp"
#include <stdexcept>

//constructor for terrain init with given parameters

Terrain::Terrain(const TerrainParameters &parameters)
    : width_(parameters.width), height_(parameters.height) {
  if (width_ <= 0 || height_ <= 0 || width_ % 2 == 0 || height_ % 2 == 0) {
    throw std::invalid_argument(
        "Terrain width and height must be positive numbers");
  }

  //cell empty at start.

  cells_ = std::vector<std::vector<Cell>>(height_, std::vector<Cell>(width_));

  //colony in center of the map.

  cell(center()).setType(CellType::COLONY);
}
//center of map 

Position Terrain::center() const { return {width_ / 2, height_ / 2}; }

//check if position is in map

bool Terrain::inBounds(Position position) const {
  return position.x >= 0 && position.x < width_ && position.y >= 0 &&
         position.y < height_;
}
//get cell at position 

Cell &Terrain::cell(Position position) {
  if (!inBounds(position)) {
    throw std::out_of_range("Position is outside the terrain");
  }
  return cells_[position.y][position.x];
}
