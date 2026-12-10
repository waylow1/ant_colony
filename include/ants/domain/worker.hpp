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
  void search(Position destination);
  Position previousPosition() const;
  void returnStep();
  void resetPath();
  void takeFood(int &availableFood);
  void bringBackFood(double &foodStock);
  int dropFood() noexcept;
  double dropPheromone();

private:
  int carriedFood_ = 0;
  int pheromoneReserve_ = Constants::workerPheromoneReserve;
  std::vector<Position> path_;
};
