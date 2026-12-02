#include "ants/domain/ant.hpp"

#include <cmath>
#include <stdexcept>
using namespace std;

Ant::Ant(int lifeSpan, int age, Position position)
    : position_(position), age_(age), lifeSpan_(lifeSpan), alive_(age < lifeSpan) {
    if (lifeSpan <= 0 || age < 0 || age > lifeSpan) {
        throw invalid_argument("Invalid ant age or lifespan");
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

void Ant::eat(double& foodStock) {
    requireAlive();
    if (!isfinite(foodStock) || foodStock < 0) {
        throw invalid_argument("Invalid food stock");
    }
    if (foodStock < foodConsumption()) {
        die();
        return;
    }
    foodStock -= foodConsumption();
}

void Ant::move(Position destination) {
    requireAlive();
    memory_.push_back(position_);
    position_ = destination;
}

void Ant::die() noexcept {
    alive_ = false;
}
