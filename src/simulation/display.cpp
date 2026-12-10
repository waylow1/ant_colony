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
}

void Display::render(const Terrain &terrain, std::ostream &output, int maxWidth,
                     int maxHeight) const {
  if (maxWidth <= 0 || maxHeight <= 0) {
    throw std::invalid_argument("Display dimensions must be positive");
  }

  const int columns = std::min(terrain.width(), maxWidth);
  const int rows = std::min(terrain.height(), maxHeight);
  output << "Terrain " << terrain.width() << 'x' << terrain.height()
         << " (aperçu " << columns << 'x' << rows << ")\n";
  output << "Légende : C colonie | $ nourriture | # obstacle | . case libre\n";
  output << " +" << std::string(columns, '-') << "+\n";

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
      for (int y = startY; y < endY; ++y) {
        for (int x = startX; x < endX; ++x) {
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
      output << symbol(selected);
    }
    output << "|\n";
  }
  output << " +" << std::string(columns, '-') << "+\n";
}