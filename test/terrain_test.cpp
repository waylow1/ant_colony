#include "ants/simulation/terrain.hpp"

#include <iostream>
#include <stdexcept>

namespace {
void check(bool value, const char *message) {
  if (!value) {
    throw std::runtime_error(message);
  }
}

void testDefaultTerrain() {
  Terrain terrain;
  check(terrain.width() == 211, "Default width");
  check(terrain.height() == 201, "Default height");
  check(terrain.center() == Position{105, 100}, "Default center");
}

void testColonyIsOnlyOnCenter() {
  Terrain terrain(TerrainParameters{7, 5});
  for (int y = 0; y < terrain.height(); ++y) {
    for (int x = 0; x < terrain.width(); ++x) {
      Position position{x, y};
      if (position == terrain.center()) {
        check(terrain.cell(position).type() == CellType::COLONY,
              "Center is not the colony");
      } else {
        check(terrain.cell(position).type() == CellType::EMPTY,
              "Cell is not empty");
      }
    }
  }
}

void testOutsidePositions() {
  Terrain terrain(TerrainParameters{3, 3});
  check(terrain.inBounds({0, 0}), "Top-left corner");
  check(terrain.inBounds({2, 2}), "Bottom-right corner");
  check(!terrain.inBounds({-1, 0}), "Left of the terrain");
  check(!terrain.inBounds({0, 3}), "Below the terrain");

  bool threw = false;
  try {
    terrain.cell({3, 0});
  } catch (const std::out_of_range &) {
    threw = true;
  }
  check(threw, "Access outside the terrain was accepted");
}

void testEvenSizeIsRefused() {
  bool threw = false;
  try {
    Terrain terrain(TerrainParameters{4, 5});
  } catch (const std::invalid_argument &) {
    threw = true;
  }
  check(threw, "Even width was accepted");
}
} // namespace

int main() {
  try {
    testDefaultTerrain();
    testColonyIsOnlyOnCenter();
    testOutsidePositions();
    testEvenSizeIsRefused();
  } catch (const std::exception &error) {
    std::cerr << "Terrain test failed: " << error.what() << '\n';
    return 1;
  }
  return 0;
}
