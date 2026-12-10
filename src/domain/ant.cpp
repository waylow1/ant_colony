#include "ants/domain/ant.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>
using namespace std;

Ant::Ant(int lifeSpan, int age, Position position, AntBehaviors behaviors)
    : position_(position), age_(age), lifeSpan_(lifeSpan),
      alive_(age < lifeSpan), behaviors_(std::move(behaviors)) {
  if (lifeSpan <= 0 || age < 0 || age > lifeSpan) {
    throw invalid_argument("Invalid ant age or lifespan");
  }
  if (!behaviors_.eating || !behaviors_.moving) {
    throw invalid_argument("Ant behaviors must not be null");
  }
}

void Ant::requireAlive() const {
  if (!alive_) {
    throw logic_error("A dead ant cannot act");
  }
}

void Ant::advanceDay() {
  requireAlive();
  ++age_;
  if (age_ >= lifeSpan_) {
    die();
  }
}

void Ant::eat(double &foodStock) {
  requireAlive();
  if (!isfinite(foodStock) || foodStock < 0) {
    throw invalid_argument("Invalid food stock");
  }
  if (!behaviors_.eating->eat(foodStock, foodConsumption(), daysWithoutFood_)) {
    die();
  }
}

void Ant::move(Position destination) {
  requireAlive();
  behaviors_.moving->move(position_, memory_, destination);
}

void Ant::die() noexcept { alive_ = false; }
