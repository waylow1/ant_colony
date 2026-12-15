#include "ants/simulation/display.hpp"
#include "ants/simulation/terrain.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
void check(bool value, const char *message) {
  if (!value) {
    throw std::runtime_error(message);
  }
}

bool near(double value, double expected) {
  return std::abs(value - expected) < 1e-9;
}

void testDefaultSize() {
  Terrain terrain;
  check(terrain.width() == 211 && terrain.height() == 201, "Wrong default size");
  check(terrain.center() == Position{105, 100}, "Wrong center");
}

void testColonyStartsOnCenter() {
  Terrain terrain(TerrainParameters{7, 5});
  check(terrain.cell(terrain.center()).type() == CellType::COLONY,
        "Center is not the colony");
  check(terrain.colonyCells() == 1, "Colony has more than one cell");
}

void testInBounds() {
  Terrain terrain(TerrainParameters{3, 3});
  check(terrain.inBounds({2, 2}), "Corner is out of bounds");
  check(!terrain.inBounds({-1, 0}) && !terrain.inBounds({0, 3}),
        "Outside position is in bounds");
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

void testGeneratedTerrain() {
  Terrain terrain;
  std::srand(42);
  terrain.generate();

  int obstacles = 0;
  int largeFoodCells = 0;
  for (int y = 0; y < terrain.height(); ++y) {
    for (int x = 0; x < terrain.width(); ++x) {
      const Cell &cell = terrain.cell({x, y});
      if (cell.type() == CellType::OBSTACLE) {
        ++obstacles;
      }
      if (cell.food() == Constants::largeFoodPerCell) {
        ++largeFoodCells;
      }
    }
  }
  const double coverage =
      static_cast<double>(obstacles) / (terrain.width() * terrain.height());
  check(coverage > 0.25 && coverage < 0.35, "Obstacles do not cover 30 %");
  check(largeFoodCells == 2 * Constants::largeFoodCells,
        "Wrong number of large food cells");
}

void testDisplay() {
  Terrain terrain(TerrainParameters{3, 3});
  terrain.cell({0, 0}).setType(CellType::OBSTACLE);
  terrain.cell({2, 2}).setFood(10);
  std::ostringstream output;
  Display{}.render(terrain, output);
  check(output.str().find(" |#..|\n |.C.|\n |..$|\n") != std::string::npos,
        "Display does not show the terrain");
}

void testColonyGrowsNextToCenter() {
  Terrain terrain(TerrainParameters{7, 7});
  terrain.growColony(5);
  check(terrain.colonyCells() == 5, "Colony did not grow");
  check(terrain.cell({4, 3}).type() == CellType::COLONY &&
            terrain.cell({3, 4}).type() == CellType::COLONY,
        "Colony did not grow next to the center");
}

void testColonyDoesNotGrowOnObstacles() {
  Terrain terrain(TerrainParameters{5, 5});
  terrain.cell({3, 2}).setType(CellType::OBSTACLE);
  terrain.growColony(5);
  check(terrain.cell({3, 2}).type() == CellType::OBSTACLE,
        "Colony grew over an obstacle");
}

void testPheromoneLevelIsCapped() {
  Cell cell;
  cell.addPheromones(600);
  cell.addPheromones(600);
  check(cell.pheromones() == Constants::pheromoneMax, "Level is not capped");
}

void testPheromoneEvaporation() {
  Terrain terrain(TerrainParameters{1, 1});
  terrain.cell({0, 0}).setPheromones(100);
  terrain.evaporateAndDiffusePheromones();
  check(near(terrain.cell({0, 0}).pheromones(),
             100 * (1 - Constants::pheromoneEvaporationRate)),
        "Wrong evaporation");
}

void testPheromoneDiffusionKeepsTotal() {
  Terrain terrain(TerrainParameters{3, 3});
  terrain.cell({1, 1}).setPheromones(100);
  terrain.evaporateAndDiffusePheromones();

  double total = 0;
  for (int y = 0; y < 3; ++y) {
    for (int x = 0; x < 3; ++x) {
      total += terrain.cell({x, y}).pheromones();
    }
  }
  check(terrain.cell({0, 0}).pheromones() > 0, "Neighbor got no pheromones");
  check(near(total, 100 * (1 - Constants::pheromoneEvaporationRate)),
        "Diffusion created or lost pheromones");
}
} // namespace

int main() {
  try {
    testDefaultSize();
    testColonyStartsOnCenter();
    testInBounds();
    testEvenSizeIsRefused();
    testGeneratedTerrain();
    testDisplay();
    testColonyGrowsNextToCenter();
    testColonyDoesNotGrowOnObstacles();
    testPheromoneLevelIsCapped();
    testPheromoneEvaporation();
    testPheromoneDiffusionKeepsTotal();
  } catch (const std::exception &error) {
    std::cerr << "Terrain test failed: " << error.what() << '\n';
    return 1;
  }
  return 0;
}
