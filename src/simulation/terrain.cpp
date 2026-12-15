#include "ants/simulation/terrain.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <stdexcept>
#include <vector>

namespace {
const std::array<Position, 4> directions = {
    Position{1, 0}, Position{-1, 0}, Position{0, 1}, Position{0, -1}};

const std::array<Position, 8> neighborDirections = {
    Position{1, 0},  Position{-1, 0}, Position{0, 1},  Position{0, -1},
    Position{1, 1},  Position{1, -1}, Position{-1, 1}, Position{-1, -1}};

bool placeLargeFoodCluster(Terrain &terrain, bool nearTop) {
  static_assert(Constants::largeFoodCells == 5,
                "The large food cluster shape requires five cells");
  const int band = std::max(2, terrain.height() / 10);

  for (int attempt = 0; attempt < 512; ++attempt) {
    const int x = std::rand() % (terrain.width() - 2);
    const int depth = std::rand() % (band - 1);
    const int y = nearTop ? depth : terrain.height() - 1 - depth;
    const int verticalDirection = nearTop ? 1 : -1;
    const std::array<Position, Constants::largeFoodCells> cluster = {
        Position{x, y},
        Position{x + 1, y},
        Position{x, y + verticalDirection},
        Position{x + 1, y + verticalDirection},
        Position{x + 2, y + verticalDirection}};

    const bool isAvailable = std::all_of(
        cluster.begin(), cluster.end(), [&terrain](Position position) {
          return terrain.cell(position).type() == CellType::EMPTY;
        });
    if (!isAvailable) {
      continue;
    }

    for (Position position : cluster) {
      terrain.cell(position).setFood(Constants::largeFoodPerCell);
    }
    return true;
  }

  return false;
}

// Grow each group through the four side-adjacent cells.
int placeObstacleGroup(Terrain &terrain, int requestedSize) {
  for (int groupSize = requestedSize; groupSize > 0; --groupSize) {
    for (int attempt = 0; attempt < 64; ++attempt) {
      const Position start{std::rand() % terrain.width(),
                           std::rand() % terrain.height()};
      if (terrain.cell(start).type() != CellType::EMPTY) {
        continue;
      }

      std::vector<Position> frontier{start};
      std::vector<Position> group;
      while (!frontier.empty() &&
             static_cast<int>(group.size()) < groupSize) {
        const std::size_t index = std::rand() % frontier.size();
        const Position position = frontier[index];
        frontier[index] = frontier.back();
        frontier.pop_back();

        if (terrain.cell(position).type() != CellType::EMPTY) {
          continue;
        }

        terrain.cell(position).setType(CellType::OBSTACLE);
        group.push_back(position);
        for (Position direction : directions) {
          const Position neighbor{position.x + direction.x,
                                  position.y + direction.y};
          if (terrain.inBounds(neighbor) &&
              terrain.cell(neighbor).type() == CellType::EMPTY) {
            frontier.push_back(neighbor);
          }
        }
      }

      if (static_cast<int>(group.size()) == groupSize) {
        return groupSize;
      }
      for (Position position : group) {
        terrain.cell(position).setType(CellType::EMPTY);
      }
    }
  }

  return 0;
}

bool hasNearbyFood(const Terrain &terrain, Position position) {
  for (int y = std::max(0, position.y - 1);
       y <= std::min(terrain.height() - 1, position.y + 1); ++y) {
    for (int x = std::max(0, position.x - 1);
         x <= std::min(terrain.width() - 1, position.x + 1); ++x) {
      if (terrain.cell({x, y}).type() == CellType::FOOD) {
        return true;
      }
    }
  }
  return false;
}

void placeObstacles(Terrain &terrain, int area) {
  const int target =
      static_cast<int>(std::lround(area * Constants::obstacleCoverage));
  int placed = 0;

  while (placed < target) {
    const int draw = std::rand() % Constants::percent;
    int size = 1;
    while (draw >= Constants::obstacleSizeThresholds[size - 1]) {
      ++size;
    }
    size = std::min(size, target - placed);
    const int added = placeObstacleGroup(terrain, size);
    if (added == 0) {
      throw std::runtime_error("Could not place the requested obstacles");
    }
    placed += added;
  }
}

void placeSmallFoodStocks(Terrain &terrain, int area) {
  const int target =
      static_cast<int>(std::lround(area * Constants::smallFoodCoverage));
  std::vector<Position> candidates;
  candidates.reserve(area);
  for (int y = 0; y < terrain.height(); ++y) {
    for (int x = 0; x < terrain.width(); ++x) {
      const Position position{x, y};
      if (terrain.cell(position).type() == CellType::EMPTY) {
        candidates.push_back(position);
      }
    }
  }
  for (std::size_t remaining = candidates.size(); remaining > 1; --remaining) {
    const std::size_t selected = std::rand() % remaining;
    std::swap(candidates[remaining - 1], candidates[selected]);
  }

  int placed = 0;
  for (Position position : candidates) {
    if (placed == target) {
      break;
    }
    if (!hasNearbyFood(terrain, position)) {
      terrain.cell(position).setFood(Constants::smallFoodStock);
      ++placed;
    }
  }
  if (placed != target) {
    throw std::runtime_error("Could not place the requested small food stocks");
  }
}
} // namespace

Terrain::Terrain(const TerrainParameters &parameters)
    : width_(parameters.width), height_(parameters.height) {
  if (width_ <= 0 || height_ <= 0 || width_ % 2 == 0 || height_ % 2 == 0) {
    throw std::invalid_argument(
        "Terrain width and height must be positive odd numbers");
  }

  cells_ = std::vector<std::vector<Cell>>(height_, std::vector<Cell>(width_));
  cell(center()).setType(CellType::COLONY);
}

Position Terrain::center() const { return {width_ / 2, height_ / 2}; }

bool Terrain::inBounds(Position position) const {
  return position.x >= 0 && position.x < width_ && position.y >= 0 &&
         position.y < height_;
}

Cell &Terrain::cell(Position position) {
  if (!inBounds(position)) {
    throw std::out_of_range("Position is outside the terrain");
  }
  return cells_[position.y][position.x];
}

const Cell &Terrain::cell(Position position) const {
  if (!inBounds(position)) {
    throw std::out_of_range("Position is outside the terrain");
  }
  return cells_[position.y][position.x];
}

void Terrain::generate() {
  if (width_ < 5 || height_ < 7) {
    throw std::invalid_argument(
        "Terrain generation requires a width of at least 5 and a height of "
        "at least 7");
  }

  cells_ = std::vector<std::vector<Cell>>(height_, std::vector<Cell>(width_));
  cell(center()).setType(CellType::COLONY);

  if (!placeLargeFoodCluster(*this, true) ||
      !placeLargeFoodCluster(*this, false)) {
    throw std::runtime_error("Could not place both large food clusters");
  }

  const int area = width_ * height_;
  placeObstacles(*this, area);
  placeSmallFoodStocks(*this, area);
}

int Terrain::colonyCells() const {
  int count = 0;
  for (int y = 0; y < height_; ++y) {
    for (int x = 0; x < width_; ++x) {
      if (cells_[y][x].type() == CellType::COLONY) {
        ++count;
      }
    }
  }
  return count;
}

void Terrain::growColony(int cells) {
  int count = colonyCells();
  while (count < cells) {
    bool found = false;
    Position best;
    int bestDistance = 0;
    for (int y = 0; y < height_; ++y) {
      for (int x = 0; x < width_; ++x) {
        const Position position{x, y};
        if (cell(position).type() != CellType::EMPTY) {
          continue;
        }
        bool touchesColony = false;
        for (Position direction : directions) {
          const Position neighbor{x + direction.x, y + direction.y};
          if (inBounds(neighbor) &&
              cell(neighbor).type() == CellType::COLONY) {
            touchesColony = true;
          }
        }
        const int dx = x - center().x;
        const int dy = y - center().y;
        const int distance = dx * dx + dy * dy;
        if (touchesColony && (!found || distance < bestDistance)) {
          found = true;
          best = position;
          bestDistance = distance;
        }
      }
    }
    if (!found) {
      return;
    }
    cell(best).setType(CellType::COLONY);
    cell(best).setExplored();
    ++count;
  }
}

void Terrain::evaporateAndDiffusePheromones() {
  std::vector<std::vector<double>> next(height_,
                                        std::vector<double>(width_, 0.0));

  for (int y = 0; y < height_; ++y) {
    for (int x = 0; x < width_; ++x) {
      const double level = cells_[y][x].pheromones() *
                           (1.0 - Constants::pheromoneEvaporationRate);
      if (level == 0.0) {
        continue;
      }

      std::vector<Position> neighbors;
      for (Position direction : neighborDirections) {
        const Position neighbor{x + direction.x, y + direction.y};
        if (inBounds(neighbor) && cell(neighbor).type() != CellType::OBSTACLE) {
          neighbors.push_back(neighbor);
        }
      }

      double spread = 0.0;
      if (!neighbors.empty()) {
        spread = level * Constants::pheromoneDiffusionRate;
      }
      next[y][x] += level - spread;
      for (Position neighbor : neighbors) {
        next[neighbor.y][neighbor.x] += spread / neighbors.size();
      }
    }
  }

  for (int y = 0; y < height_; ++y) {
    for (int x = 0; x < width_; ++x) {
      double level = next[y][x];
      if (level < Constants::pheromoneMinimum) {
        level = 0.0;
      }
      cells_[y][x].setPheromones(level);
    }
  }
}
