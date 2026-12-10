#pragma once

#include "ants/domain/behaviors/ant_behaviors.hpp"

class StandardEatingBehavior : public EatingBehavior {
public:
  bool eat(double &foodStock, double amount,
           int &daysWithoutFood) const override;
};

class SlaveEatingBehavior : public EatingBehavior {
public:
  bool eat(double &foodStock, double amount,
           int &daysWithoutFood) const override;
};

class RememberingMovingBehavior : public MovingBehavior {
public:
  void move(Position &position, std::vector<Position> &memory,
            Position destination) const override;
};
