#include "ants/simulation/terrain.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace {
constexpr double obstacleCoverage = 0.30;
constexpr double smallFoodCoverage = 0.0002;
constexpr int largeFoodPerCell = 20000;

const std::array<Position, 4> directions = {
    Position{1, 0}, Position{-1, 0}, Position{0, 1}, Position{0, -1}};

bool placeLargeFoodCluster(Terrain &terrain, std::mt19937 &random,
                           bool nearTop) {
  const int band = std::max(2, terrain.height() / 10);
  std::uniform_int_distribution<int> xDistribution(0, terrain.width() - 3);
  std::uniform_int_distribution<int> depthDistribution(0, band - 2);

  for (int attempt = 0; attempt < 512; ++attempt) {
    const int x = xDistribution(random);
    const int depth = depthDistribution(random);
    const int y = nearTop ? depth : terrain.height() - 1 - depth;
    const int verticalDirection = nearTop ? 1 : -1;
    const std::array<Position, 5> cluster = {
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
      terrain.cell(position).setFood(largeFoodPerCell);
    }
    return true;
  }

  return false;
}

// Grow each group through the four side-adjacent cells.
int placeObstacleGroup(Terrain &terrain, std::mt19937 &random,
                       int requestedSize) {
  std::uniform_int_distribution<int> xDistribution(0, terrain.width() - 1);
  std::uniform_int_distribution<int> yDistribution(0, terrain.height() - 1);

  for (int groupSize = requestedSize; groupSize > 0; --groupSize) {
    for (int attempt = 0; attempt < 64; ++attempt) {
      const Position start{xDistribution(random), yDistribution(random)};
      if (terrain.cell(start).type() != CellType::EMPTY) {
        continue;
      }

      std::vector<Position> frontier{start};
      std::vector<Position> group;
      while (!frontier.empty() &&
             static_cast<int>(group.size()) < groupSize) {
        std::uniform_int_distribution<std::size_t> frontierDistribution(
            0, frontier.size() - 1);
        const std::size_t index = frontierDistribution(random);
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

void placeObstacles(Terrain &terrain, std::mt19937 &random, int area) {
  const int target = static_cast<int>(std::lround(area * obstacleCoverage));
  std::discrete_distribution<int> groupSizeDistribution{50, 30, 10, 5, 4, 1};
  int placed = 0;

  while (placed < target) {
    const int size = std::min(1 + groupSizeDistribution(random),
                              target - placed);
    const int added = placeObstacleGroup(terrain, random, size);
    if (added == 0) {
      throw std::runtime_error("Could not place the requested obstacles");
    }
    placed += added;
  }
}

void placeSmallFoodStocks(Terrain &terrain, std::mt19937 &random, int area) {
  const int target = static_cast<int>(std::lround(area * smallFoodCoverage));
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
  std::shuffle(candidates.begin(), candidates.end(), random);

  int placed = 0;
  for (Position position : candidates) {
    if (placed == target) {
      break;
    }
    if (!hasNearbyFood(terrain, position)) {
      terrain.cell(position).setFood(10);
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

void Terrain::generate(std::mt19937 &random) {
  if (width_ < 5 || height_ < 7) {
    throw std::invalid_argument(
        "Terrain generation requires a width of at least 5 and a height of "
        "at least 7");
  }

  cells_ = std::vector<std::vector<Cell>>(height_, std::vector<Cell>(width_));
  cell(center()).setType(CellType::COLONY);

  if (!placeLargeFoodCluster(*this, random, true) ||
      !placeLargeFoodCluster(*this, random, false)) {
    throw std::runtime_error("Could not place both large food clusters");
  }

  const int area = width_ * height_;
  placeObstacles(*this, random, area);
  placeSmallFoodStocks(*this, random, area);
}
