#include "ants/simulation/display.hpp"

#include <algorithm>
#include <ostream>
#include <stdexcept>
#include <string>

namespace {
char symbol(CellType type) {
  switch (type) {
  case CellType::COLONY:
    return 'C';
  case CellType::FOOD:
    return '$';
  case CellType::OBSTACLE:
    return '#';
  case CellType::EMPTY:
    return '.';
  }
  return '?';
}

const double visibleTrail = 1.0;
const char trailSymbol = '~';
}

void Display::render(const Terrain &terrain, std::ostream &output, int maxWidth,
                     int maxHeight, const std::vector<DisplayAnt> &ants) const {
  if (maxWidth <= 0 || maxHeight <= 0) {
    throw std::invalid_argument("Display dimensions must be positive");
  }

  const int columns = std::min(terrain.width(), maxWidth);
  const int rows = std::min(terrain.height(), maxHeight);
  output << "Terrain " << terrain.width() << 'x' << terrain.height()
         << " (aperçu " << columns << 'x' << rows << ")\n";
  output << " +" << std::string(columns, '-') << "+\n";

  std::vector<std::vector<char>> antSymbols(
      rows, std::vector<char>(columns, '\0'));
  for (const DisplayAnt &ant : ants) {
    const Position position = ant.position;
    if (!terrain.inBounds(position)) {
      throw std::out_of_range("Ant is outside the terrain");
    }
    if (ant.symbol != 'R' && ant.symbol != 'E' && ant.symbol != 'O' &&
        ant.symbol != 'S' && ant.symbol != 'X') {
      throw std::invalid_argument("Unknown ant display symbol");
    }
    const int displayX = ((position.x + 1) * columns - 1) / terrain.width();
    const int displayY = ((position.y + 1) * rows - 1) / terrain.height();
    char &current = antSymbols[displayY][displayX];
    if (current == '\0') {
      current = ant.symbol;
    } else if (current != ant.symbol) {
      current = '*';
    }
  }

  for (int displayY = 0; displayY < rows; ++displayY) {
    const int startY = displayY * terrain.height() / rows;
    const int endY = (displayY + 1) * terrain.height() / rows;
    output << " |";
    for (int displayX = 0; displayX < columns; ++displayX) {
      const int startX = displayX * terrain.width() / columns;
      const int endX = (displayX + 1) * terrain.width() / columns;
      int emptyCells = 0;
      int obstacleCells = 0;
      bool containsFood = false;
      bool containsColony = false;
      bool containsTrail = false;
      for (int y = startY; y < endY; ++y) {
        for (int x = startX; x < endX; ++x) {
          if (terrain.cell({x, y}).pheromones() >= visibleTrail) {
            containsTrail = true;
          }
          const CellType candidate = terrain.cell({x, y}).type();
          switch (candidate) {
          case CellType::COLONY:
            containsColony = true;
            break;
          case CellType::FOOD:
            containsFood = true;
            break;
          case CellType::OBSTACLE:
            ++obstacleCells;
            break;
          case CellType::EMPTY:
            ++emptyCells;
            break;
          }
        }
      }
      CellType selected = CellType::EMPTY;
      if (containsColony) {
        selected = CellType::COLONY;
      } else if (containsFood) {
        selected = CellType::FOOD;
      } else if (obstacleCells >= emptyCells) {
        selected = CellType::OBSTACLE;
      }
      if (antSymbols[displayY][displayX] != '\0') {
        output << (containsColony ? '@' : antSymbols[displayY][displayX]);
      } else if (containsTrail && selected != CellType::COLONY &&
                 selected != CellType::FOOD) {
        output << trailSymbol;
      } else {
        output << symbol(selected);
      }
    }
    output << "|\n";
  }
  output << " +" << std::string(columns, '-') << "+\n";
}