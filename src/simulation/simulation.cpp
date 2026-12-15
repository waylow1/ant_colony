#include "ants/simulation/simulation.hpp"

#include "ants/domain/scout.hpp"
#include "ants/domain/soldier.hpp"
#include "ants/domain/worker.hpp"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>
#include <iostream>
#include <fstream>

Simulation::Simulation(Terrain terrain, AntBehaviors behaviors)
    : terrain_(std::move(terrain)), behaviors_(std::move(behaviors)),
      queen_(behaviors_) {
  queen_.move(terrain_.center());
  terrain_.cell(terrain_.center()).setExplored();
  fileManager_ = FileManager();

}

void Simulation::playTurn() {
  if (finished()) {
    throw std::logic_error("The simulation has already finished");
  }

  moveAnts();
  ++hours_;
  if (hours_ % Constants::hoursPerDay == 0) {
    finishDay();
  }
}

void Simulation::dumpGnuplot() {

  int scouts = 0;
  int soldiers = 0;
  int workers = 0;
  for (const auto &ant : ants_) {
    if (dynamic_cast<const Scout *>(ant.get()) != nullptr) {
      ++scouts;
    } else if (dynamic_cast<const Soldier *>(ant.get()) != nullptr) {
      ++soldiers;
    } else if (dynamic_cast<const Worker *>(ant.get()) != nullptr) {
      ++workers;
    }
  }

  fileManager_.write(std::to_string(hours_ / Constants::hoursPerDay) + ' ' +
                     std::to_string(scouts) + ' ' +
                     std::to_string(soldiers) + ' ' +
                     std::to_string(workers) + ' ' +
                     std::to_string(foodStock_));

}

void Simulation::notifyQueenAttacked() {
  if (finished()) {
    throw std::logic_error("The simulation has already finished");
  }
  queen_.setAttacked();
}

void Simulation::moveAnts() {
  const std::array<Position, 8> directions = {
      Position{1, 0},  Position{-1, 0}, Position{0, 1},  Position{0, -1},
      Position{1, 1},  Position{1, -1}, Position{-1, 1}, Position{-1, -1}};
  std::vector<std::vector<int>> occupancy(
      terrain_.height(), std::vector<int>(terrain_.width(), 0));
  ++occupancy[queen_.position().y][queen_.position().x];
  for (const auto &ant : ants_) {
    ++occupancy[ant->position().y][ant->position().x];
  }

  const auto canEnter = [&](Position destination) {
    if (!terrain_.inBounds(destination)) {
      return false;
    }
    const CellType type = terrain_.cell(destination).type();
    const int capacity = type == CellType::COLONY
                             ? Constants::colonyCellCapacity
                             : Constants::cellCapacity;
    return type != CellType::OBSTACLE &&
           occupancy[destination.y][destination.x] < capacity;
  };
  const auto randomDestination = [&](Position position, bool exploredOnly,
                                     std::vector<Position> &destinations) {
    for (Position direction : directions) {
      const Position destination{position.x + direction.x,
                                 position.y + direction.y};
      if (canEnter(destination) &&
          (!exploredOnly || terrain_.cell(destination).explored())) {
        destinations.push_back(destination);
      }
    }
  };

  for (const auto &ant : ants_) {
    auto *scout = dynamic_cast<Scout *>(ant.get());
    if (scout == nullptr || !scout->major()) {
      continue;
    }
    std::vector<Position> destinations;
    randomDestination(scout->position(), false, destinations);
    if (!destinations.empty()) {
      const Position destination = destinations[std::rand() % destinations.size()];
      --occupancy[scout->position().y][scout->position().x];
      scout->explore(destination);
      ++occupancy[destination.y][destination.x];
      terrain_.cell(destination).setExplored();
    }
  }

  for (const auto &ant : ants_) {
    auto *worker = dynamic_cast<Worker *>(ant.get());
    if (worker == nullptr || dynamic_cast<Scout *>(ant.get()) != nullptr ||
        !worker->major()) {
      continue;
    }

    if (worker->carriedFood() != 0) {
      const Position destination = worker->previousPosition();
      if (canEnter(destination)) {
        --occupancy[worker->position().y][worker->position().x];
        worker->returnStep();
        ++occupancy[destination.y][destination.x];
        if (destination == terrain_.center()) {
          worker->bringBackFood(foodStock_);
          worker->resetPath();
        }
      }
      continue;
    }

    Cell &current = terrain_.cell(worker->position());
    if (current.food() > 0) {
      int food = current.food();
      worker->takeFood(food);
      current.setFood(food);
      continue;
    }

    std::vector<Position> destinations;
    randomDestination(worker->position(), true, destinations);
    if (destinations.empty()) {
      continue;
    }
    const Position destination = destinations[std::rand() % destinations.size()];
    --occupancy[worker->position().y][worker->position().x];
    worker->search(destination);
    ++occupancy[destination.y][destination.x];
    if (destination == terrain_.center()) {
      worker->resetPath();
    }
    Cell &cell = terrain_.cell(destination);
    if (cell.food() > 0) {
      int food = cell.food();
      worker->takeFood(food);
      cell.setFood(food);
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
    if (!ant->alive()) {
      auto *worker = dynamic_cast<Worker *>(ant.get());
      if (worker != nullptr && worker->carriedFood() > 0) {
        Cell &cell = terrain_.cell(worker->position());
        if ((cell.type() != CellType::EMPTY && cell.type() != CellType::FOOD) ||
            cell.food() > std::numeric_limits<int>::max() - worker->carriedFood()) {
          throw std::logic_error("Cannot drop food on this cell");
        }
        cell.setFood(cell.food() + worker->dropFood());
      }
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