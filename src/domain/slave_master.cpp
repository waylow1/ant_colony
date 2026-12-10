#include "ants/domain/slave_master.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

SlaveMaster::SlaveMaster(Position position, AntBehaviors behaviors)
    : Ant(Constants::antLifeDays, 0, position, std::move(behaviors)) {}

void SlaveMaster::act() { advanceDay(); }

void SlaveMaster::stealLarvae(int &availableLarvae) {
  requireAlive();
  if (availableLarvae < 0) {
    throw std::invalid_argument("Invalid larvae count");
  }
  const int stolen = std::min(Constants::maxStolenLarvae - larvae_, availableLarvae);
  larvae_ += stolen;
  availableLarvae -= stolen;
}
