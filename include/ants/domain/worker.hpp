#pragma once

#include "ants/domain/ant.hpp"

class Worker : public Ant {
public:
  explicit Worker(Position position = {},
                  AntBehaviors behaviors = defaultAntBehaviors());
  void act() override;
  virtual bool major() const noexcept { return age() >= Constants::workerMaturityDays; }
  int carriedFood() const noexcept { return carriedFood_; }
  int pheromoneReserve() const noexcept { return pheromoneReserve_; }
  void takeFood(int &availableFood);
  void bringBackFood(double &foodStock);
  double dropPheromone();

private:
  int carriedFood_ = 0;
  int pheromoneReserve_ = Constants::workerPheromoneReserve;
};
