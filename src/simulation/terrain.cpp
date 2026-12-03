#include "ants/simulation/terrain.hpp"

void Terrain::generate() {

  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      Cell cell(x, y, CellType::EMPTY);

      int r = rand() % 100;

      if (x == height / 2 && y == width / 2) {
        cell = Cell(x, y, CellType::COLONY);
      }

      this->cells.push_back(cell);
    }
  }
}