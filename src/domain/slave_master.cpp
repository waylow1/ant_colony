#include "ants/domain/slave_master.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

SlaveMaster::SlaveMaster(Position position) : Ant(365, 0, position) {}

void SlaveMaster::act() {
    advanceDay();
}

void SlaveMaster::eat(double& foodStock) {
    requireAlive();
    if (!std::isfinite(foodStock) || foodStock < 0) {
        throw std::invalid_argument("Invalid food stock");
    }
    if (foodStock >= foodConsumption()) {
        foodStock -= foodConsumption();
        daysWithoutFood_ = 0;
    } else if (++daysWithoutFood_ >= 10) {
        die();
    }
}

void SlaveMaster::stealLarvae(int& availableLarvae) {
    requireAlive();
    if (availableLarvae < 0) {
        throw std::invalid_argument("Invalid larvae count");
    }
    const int stolen = std::min(2 - larvae_, availableLarvae);
    larvae_ += stolen;
    availableLarvae -= stolen;
}
