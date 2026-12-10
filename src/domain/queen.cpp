#include "ants/domain/queen.hpp"

#include <utility>

Queen::Queen() : Ant(defaultLifeSpan) {}

Queen::Queen(int lifeSpan, int age) : Ant(lifeSpan, age) {}

Queen::Queen(AntBehaviors behaviors)
    : Ant(defaultLifeSpan, 0, {}, std::move(behaviors)) {}

void Queen::act() {
  requireAlive();
  birthBlocked_ = attacked_;
  attacked_ = false;
  laidToday_ = false;
  advanceDay();
}

int Queen::layLarvae() {
  requireAlive();
  if (!canLayLarvae()) {
    return 0;
  }
  laidToday_ = true;
  return Constants::larvaePerDay;
}
