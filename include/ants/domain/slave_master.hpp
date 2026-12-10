#pragma once
#include "ants/domain/ant.hpp"

class SlaveMaster : public Ant {
public:
  explicit SlaveMaster(Position position = {},
                       AntBehaviors behaviors = slaveAntBehaviors());
  void act() override;
  void stealLarvae(int &availableLarvae);
  int larvae() const noexcept { return larvae_; }
  using Ant::daysWithoutFood;

private:
  int larvae_ = 0;
};
