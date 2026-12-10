#include "ants/simulation/terrain.hpp"
#include "ants/simulation/display.hpp"

#include <iostream>
#include <random>
#include <sstream>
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

void testGeneratedTerrain() {
  const TerrainParameters parameters{211, 201};
  Terrain terrain(parameters);
  std::mt19937 random(42);
  terrain.generate(random);

  int obstacles = 0;
  int smallFoodStocks = 0;
  int largeFoodCells = 0;
  for (int y = 0; y < terrain.height(); ++y) {
    for (int x = 0; x < terrain.width(); ++x) {
      const Cell &cell = terrain.cell({x, y});
      if (cell.type() == CellType::OBSTACLE) {
        ++obstacles;
      } else if (cell.food() == 10) {
        ++smallFoodStocks;
        check(cell.type() == CellType::FOOD, "Small food cell type");
      } else if (cell.food() == 20000) {
        ++largeFoodCells;
        check(cell.type() == CellType::FOOD, "Large food cell type");
      }
    }
  }

  check(obstacles == 12723, "Generated obstacle coverage");
  check(smallFoodStocks == 8, "Generated small food stock count");
  check(largeFoodCells == 10, "Generated large food cluster size");
  check(terrain.cell(terrain.center()).type() == CellType::COLONY,
        "Generation lost the central colony");
}

void testGenerationIsRepeatableAndDisplayable() {
  Terrain first(TerrainParameters{31, 21});
  Terrain second(TerrainParameters{31, 21});
  std::mt19937 firstRandom(1234);
  std::mt19937 secondRandom(1234);
  first.generate(firstRandom);
  second.generate(secondRandom);

  std::ostringstream output;
  Display{}.render(first, output);
  check(output.str().find("Terrain 31x21") != std::string::npos,
        "Display is missing terrain dimensions");
  check(output.str().find('C') != std::string::npos,
        "Display is missing the colony");
  check(output.str().find('#') != std::string::npos,
        "Display is missing obstacles");
  check(output.str().find('$') != std::string::npos,
        "Display is missing food");

  for (int y = 0; y < first.height(); ++y) {
    for (int x = 0; x < first.width(); ++x) {
      const Position position{x, y};
      check(first.cell(position).type() == second.cell(position).type() &&
                first.cell(position).food() == second.cell(position).food(),
            "Same seed generated different terrain");
    }
  }
}

void testGenerationRejectsTooSmallTerrain() {
  Terrain terrain(TerrainParameters{3, 3});
  std::mt19937 random(1);
  bool threw = false;
  try {
    terrain.generate(random);
  } catch (const std::invalid_argument &) {
    threw = true;
  }
  check(threw, "Generation accepted terrain too small for food clusters");
}

void testDisplayShowsIndividualCells() {
  Terrain terrain(TerrainParameters{3, 3});
  terrain.cell({0, 0}).setType(CellType::OBSTACLE);
  terrain.cell({2, 2}).setFood(10);
  std::ostringstream output;
  Display{}.render(terrain, output);
  check(output.str().find(" |#..|\n |.C.|\n |..$|\n") != std::string::npos,
        "Display did not show the actual terrain cells");
}
}

int main() {
  try {
    testDefaultTerrain();
    testColonyIsOnlyOnCenter();
    testOutsidePositions();
    testEvenSizeIsRefused();
    testGeneratedTerrain();
    testGenerationIsRepeatableAndDisplayable();
    testGenerationRejectsTooSmallTerrain();
    testDisplayShowsIndividualCells();
  } catch (const std::exception &error) {
    std::cerr << "Terrain test failed: " << error.what() << '\n';
    return 1;
  }
  return 0;
}
