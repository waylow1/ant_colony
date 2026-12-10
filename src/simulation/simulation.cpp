#include "ants/simulation/simulation.hpp"

#include "ants/domain/scout.hpp"
#include "ants/domain/soldier.hpp"
#include "ants/domain/worker.hpp"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <stdexcept>
#include <utility>
#include <vector>

Simulation::Simulation(Terrain terrain, AntBehaviors behaviors)
    : terrain_(std::move(terrain)), behaviors_(std::move(behaviors)),
      queen_(behaviors_) {
  queen_.move(terrain_.center());
  terrain_.cell(terrain_.center()).setExplored();
}

void Simulation::playTurn() {
  if (finished()) {
    throw std::logic_error("The simulation has already finished");
  }

  moveScouts();
  ++hours_;
  if (hours_ % Constants::hoursPerDay == 0) {
    finishDay();
  }
}

void Simulation::notifyQueenAttacked() {
  if (finished()) {
    throw std::logic_error("The simulation has already finished");
  }
  queen_.setAttacked();
}

void Simulation::moveScouts() {
  const std::array<Position, 8> directions = {
      Position{1, 0},  Position{-1, 0}, Position{0, 1},  Position{0, -1},
      Position{1, 1},  Position{1, -1}, Position{-1, 1}, Position{-1, -1}};
  std::vector<std::vector<int>> occupancy(
      terrain_.height(), std::vector<int>(terrain_.width(), 0));
  ++occupancy[queen_.position().y][queen_.position().x];
  for (const auto &ant : ants_) {
    ++occupancy[ant->position().y][ant->position().x];
  }

  for (const auto &ant : ants_) {
    auto *scout = dynamic_cast<Scout *>(ant.get());
    if (scout == nullptr || !scout->major()) {
      continue;
    }

    std::vector<Position> destinations;
    for (Position direction : directions) {
      const Position destination{scout->position().x + direction.x,
                                 scout->position().y + direction.y};
      if (!terrain_.inBounds(destination)) {
        continue;
      }
      const CellType type = terrain_.cell(destination).type();
      const int capacity = type == CellType::COLONY
                               ? Constants::colonyCellCapacity
                               : Constants::cellCapacity;
      if (type != CellType::OBSTACLE &&
          occupancy[destination.y][destination.x] < capacity) {
        destinations.push_back(destination);
      }
    }
    if (!destinations.empty()) {
      const Position destination = destinations[std::rand() % destinations.size()];
      --occupancy[scout->position().y][scout->position().x];
      scout->explore(destination);
      ++occupancy[destination.y][destination.x];
      terrain_.cell(destination).setExplored();
    }
  }
}

void Simulation::finishDay() {
  queen_.eat(foodStock_);
  if (!queen_.alive()) {
    return;
  }
  queen_.act();
  if (!queen_.alive()) {
    return;
  }

  for (const auto &ant : ants_) {
    ant->eat(foodStock_);
    if (ant->alive()) {
      ant->act();
    }
  }
  ants_.erase(std::remove_if(ants_.begin(), ants_.end(),
                             [](const auto &ant) { return !ant->alive(); }),
              ants_.end());

  while (larvae_ > 0) {
    ants_.push_back(createAnt());
    --larvae_;
  }

  larvae_ = queen_.layLarvae();
}

std::unique_ptr<Ant> Simulation::createAnt() {
  const Position position = terrain_.center();
  if (firstAnt_) {
    auto ant = std::make_unique<Scout>(position, behaviors_);
    firstAnt_ = false;
    return ant;
  }

  const int draw = std::rand() % Constants::percent;
  if (draw < Constants::workerBirthPercent) {
    return std::make_unique<Worker>(position, behaviors_);
  }
  if (draw < Constants::workerBirthPercent + Constants::soldierBirthPercent) {
    return std::make_unique<Soldier>(position, behaviors_);
  }
  return std::make_unique<Scout>(position, behaviors_);
}