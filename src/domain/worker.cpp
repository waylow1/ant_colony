#include "ants/domain/worker.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>
using namespace std;

Worker::Worker(Position position, AntBehaviors behaviors)
    : Ant(Constants::antLifeDays, 0, position, std::move(behaviors)) {}

void Worker::act() { advanceDay(); }

void Worker::search(Position destination) {
  requireAlive();
  const Position previous = position();
  move(destination);
  const auto visited = std::find(path_.begin(), path_.end(), destination);
  if (visited != path_.end()) {
    path_.erase(visited, path_.end());
  } else {
    path_.push_back(previous);
  }
}

Position Worker::previousPosition() const {
  if (path_.empty()) {
    throw logic_error("Worker has no path back to the colony");
  }
  return path_.back();
}

void Worker::returnStep() {
  const Position destination = previousPosition();
  move(destination);
  path_.pop_back();
}

void Worker::resetPath() { path_.clear(); }

void Worker::takeFood(int &availableFood) {
  requireAlive();
  if (availableFood < 0) {
    throw invalid_argument("Invalid available food");
  }
  if (carriedFood_ != 0 || availableFood == 0) {
    throw logic_error("Worker cannot take food");
  }
  --availableFood;
  carriedFood_ = 1;
}

void Worker::bringBackFood(double &foodStock) {
  requireAlive();
  if (!isfinite(foodStock) || foodStock < 0 ||
      !isfinite(foodStock + carriedFood_)) {
    throw std::invalid_argument("Invalid food stock");
  }
  foodStock += carriedFood_;
  carriedFood_ = 0;
  pheromoneReserve_ = Constants::workerPheromoneReserve;
}

int Worker::dropFood() noexcept {
  const int food = carriedFood_;
  carriedFood_ = 0;
  return food;
}

double Worker::dropPheromone() {
  requireAlive();
  if (pheromoneReserve_ == 0) {
    return 0.0;
  }
  return static_cast<double>(pheromoneReserve_--) /
         Constants::workerPheromoneReserve;
}
