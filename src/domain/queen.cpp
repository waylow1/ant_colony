#include "ants/domain/queen.hpp"

#include "ants/domain/scout.hpp"
#include "ants/domain/soldier.hpp"
#include "ants/domain/worker.hpp"

#include <cstdlib>
#include <stdexcept>
using namespace std;

namespace {
constexpr int workerSpawnThreshold = 80;
constexpr int soldierSpawnThreshold = 95;
}

Queen::Queen() : Ant(defaultLifeSpan) {}

Queen::Queen(int lifeSpan, int age) : Ant(lifeSpan, age) {}

void Queen::act() {
  requireAlive();
  birthBlocked_ = attacked_;
  attacked_ = false;
  advanceDay();
}

auto Queen::spawn() -> unique_ptr<Ant> {
  requireAlive();
  if (birthBlocked_) {
    throw logic_error("Queen cannot give birth after an attack");
  }
  if (firstBirth_) {
    firstBirth_ = false;
    return make_unique<Scout>(position());
  }
  const int choice = rand() % 100;
  if (choice < workerSpawnThreshold) {
    return make_unique<Worker>(position());
  }
  if (choice < soldierSpawnThreshold) {
    return make_unique<Soldier>(position());
  }
  return make_unique<Scout>(position());
}

auto Queen::giveBirth() -> vector<unique_ptr<Ant>> {
  requireAlive();
  if (birthBlocked_) {
    throw logic_error("Queen cannot give birth after an attack");
  }
  vector<unique_ptr<Ant>> offspring;
  offspring.reserve(2);
  offspring.push_back(spawn());
  offspring.push_back(spawn());
  return offspring;
}
