#pragma once

#include "ants/constants.hpp"
#include "ants/domain/behaviors/ant_behaviors.hpp"

#include <vector>

class Ant {
public:
  explicit Ant(int lifeSpan = Constants::antLifeDays, int age = 0, Position position = {},
               AntBehaviors behaviors = defaultAntBehaviors());
  virtual ~Ant() = default;

  virtual void act() = 0;
  void eat(double &foodStock);
  void move(Position destination);
  virtual void die() noexcept;

  int age() const noexcept { return age_; }
  int lifeSpan() const noexcept { return lifeSpan_; }
  bool alive() const noexcept { return alive_; }
  Position position() const noexcept { return position_; }
  const std::vector<Position> &memory() const noexcept { return memory_; }

protected:
  void advanceDay();
  void requireAlive() const;
  virtual double foodConsumption() const noexcept { return Constants::antDailyFood; }
  int daysWithoutFood() const noexcept { return daysWithoutFood_; }

private:
  Position position_;
  int age_;
  int lifeSpan_;
  bool alive_;
  std::vector<Position> memory_;
  AntBehaviors behaviors_;
  int daysWithoutFood_ = 0;
};
