#pragma once

#include "ants/domain/ant.hpp"

class Worker : public Ant {
public:
  explicit Worker(Position position = {},
                  AntBehaviors behaviors = defaultAntBehaviors());
  void act() override;
  virtual bool major() const noexcept { return age() >= Constants::workerMaturityDays; }
  int carriedFood() const noexcept { return carriedFood_; }
  double pheromoneReserve() const noexcept { return pheromoneReserve_; }
  void search(Position destination);
  Position previousPosition() const;
  void returnStep();
  void resetPath();
  void takeFood(int &availableFood);
  void bringBackFood(double &foodStock);
  int dropFood() noexcept;
  double dropPheromone();
  Position direction() const noexcept { return direction_; }
  void setDirection(Position direction);
  const std::vector<Position> &path() const noexcept { return path_; }

private:
  int carriedFood_ = 0;
  double pheromoneReserve_ = Constants::workerPheromoneReserve;
  Position direction_{1, 0};
  std::vector<Position> path_;
};
