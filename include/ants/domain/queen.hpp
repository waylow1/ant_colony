#pragma once

#include "ants/domain/ant.hpp"

class Queen : public Ant {
public:
  static constexpr int defaultLifeSpan = Constants::queenLifeDays;

  Queen();
  Queen(int lifeSpan, int age);
  explicit Queen(AntBehaviors behaviors);
  void act() override;
  [[nodiscard]] int layLarvae();
  void setAttacked() noexcept { attacked_ = true; }
  [[nodiscard]] bool canLayLarvae() const noexcept {
    return alive() && !birthBlocked_ && !laidToday_;
  }

protected:
  [[nodiscard]] auto foodConsumption() const noexcept -> double override {
    return Constants::queenDailyFood;
  }

private:
  bool attacked_ = false;
  bool birthBlocked_ = false;
  bool laidToday_ = false;
};
