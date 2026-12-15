#pragma once

#include "ants/domain/queen.hpp"
#include "ants/simulation/terrain.hpp"
#include "ants/handler/file_manager.hpp"

#include <memory>
#include <vector>

class Simulation {
public:
  Simulation(Terrain terrain, AntBehaviors behaviors = defaultAntBehaviors());

  void playTurn();
  void notifyQueenAttacked();
  int hours() const { return hours_; }
  bool finished() const { return !queen_.alive(); }
  double foodStock() const { return foodStock_; }
  int larvae() const { return larvae_; }
  const Terrain &terrain() const { return terrain_; }
  const Queen &queen() const { return queen_; }
  const std::vector<std::unique_ptr<Ant>> &ants() const { return ants_; }
  void dumpGnuplot();

private:
  void moveAnts();
  void finishDay();
  
  FileManager fileManager_;
  std::unique_ptr<Ant> createAnt();

  Terrain terrain_;
  AntBehaviors behaviors_;
  Queen queen_;
  std::vector<std::unique_ptr<Ant>> ants_;
  int larvae_ = 0;
  bool firstAnt_ = true;
  double foodStock_ = Constants::initialFoodStock;
  int hours_ = 0;
};
