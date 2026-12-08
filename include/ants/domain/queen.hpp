#pragma once

#include "ants/domain/ant.hpp"

#include <memory>
#include <vector>

class Queen : public Ant {
public:
  static constexpr int defaultLifeSpan = 3650;

  Queen();
  Queen(int lifeSpan, int age);
  void act() override;
  [[nodiscard]] auto spawn() -> std::unique_ptr<Ant>;
  [[nodiscard]] auto giveBirth() -> std::vector<std::unique_ptr<Ant>>;
  void setAttacked() noexcept { attacked_ = true; }
  [[nodiscard]] auto birthBlocked() const noexcept -> bool {
    return birthBlocked_;
  }

protected:
  [[nodiscard]] auto foodConsumption() const noexcept -> double override {
    return foodConsumptionRate;
  }

private:
  static constexpr double foodConsumptionRate = 0.01;
  bool attacked_ = false;
  bool birthBlocked_ = false;
  bool firstBirth_ = true;
};
