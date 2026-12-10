#include "ants/domain/behaviors/standard_behaviors.hpp"
#include "ants/constants.hpp"

bool StandardEatingBehavior::eat(double &foodStock, double amount,
                                 int &daysWithoutFood) const {
  if (foodStock < amount) {
    return false;
  }
  foodStock -= amount;
  daysWithoutFood = 0;
  return true;
}

bool SlaveEatingBehavior::eat(double &foodStock, double amount,
                              int &daysWithoutFood) const {
  if (foodStock >= amount) {
    foodStock -= amount;
    daysWithoutFood = 0;
    return true;
  }
  return ++daysWithoutFood < Constants::slaveDaysWithoutFood;
}

void RememberingMovingBehavior::move(Position &position,
                                    std::vector<Position> &memory,
                                    Position destination) const {
  memory.push_back(position);
  position = destination;
}

AntBehaviors defaultAntBehaviors() {
  return {std::make_shared<StandardEatingBehavior>(),
          std::make_shared<RememberingMovingBehavior>()};
}

AntBehaviors slaveAntBehaviors() {
  return {std::make_shared<SlaveEatingBehavior>(),
          std::make_shared<RememberingMovingBehavior>()};
}
