#include "ants/domain/behaviors/standard_behaviors.hpp"
#include "ants/domain/scout.hpp"
#include "ants/domain/soldier.hpp"
#include "ants/simulation/simulation.hpp"
#include "ants/simulation/worker_search.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace {
class StarvingEating : public EatingBehavior {
public:
  bool eat(double &, double, int &) const override { return false; }
};

void check(bool value, const char *message) {
  if (!value) {
    throw std::runtime_error(message);
  }
}

void playDays(Simulation &simulation, int days) {
  for (int hour = 0; hour < days * Constants::hoursPerDay; ++hour) {
    simulation.playTurn();
  }
}

std::vector<Position> allNeighbors(Position position) {
  std::vector<Position> neighbors;
  for (int dy = -1; dy <= 1; ++dy) {
    for (int dx = -1; dx <= 1; ++dx) {
      if (dx != 0 || dy != 0) {
        neighbors.push_back({position.x + dx, position.y + dy});
      }
    }
  }
  return neighbors;
}

void testFirstDay() {
  Simulation simulation(Terrain(TerrainParameters{11, 11}));
  playDays(simulation, 1);
  check(simulation.larvae() == 2, "Queen did not lay two larvae");
  check(simulation.ants().empty(), "Larvae hatched too early");
  check(std::abs(simulation.foodStock() - (Constants::initialFoodStock -
                                           Constants::queenDailyFood)) < 1e-9,
        "Queen did not eat");
}

void testFirstAntIsScout() {
  Simulation simulation(Terrain(TerrainParameters{11, 11}));
  playDays(simulation, 2);
  check(simulation.ants().size() == 2, "Larvae did not hatch");
  check(dynamic_cast<const Scout *>(simulation.ants()[0].get()) != nullptr,
        "First ant is not a scout");
}

void testScoutCannotCrossObstacles() {
  Terrain terrain(TerrainParameters{11, 11});
  for (Position neighbor : allNeighbors(terrain.center())) {
    terrain.cell(neighbor).setType(CellType::OBSTACLE);
  }
  Simulation simulation(std::move(terrain));
  playDays(simulation, 5);
  check(simulation.ants()[0]->position() == Position{5, 5},
        "Scout crossed an obstacle");
}

void testWorkerCollectsAndReturnsFood() {
  const Position center{1, 1};
  const Position foodPosition{2, 1};

  for (unsigned seed = 0; seed < 100; ++seed) {
    std::srand(seed);
    Terrain terrain(TerrainParameters{3, 3});
    for (Position neighbor : allNeighbors(center)) {
      if (neighbor != foodPosition) {
        terrain.cell(neighbor).setType(CellType::OBSTACLE);
      }
    }
    terrain.cell(foodPosition).setFood(1);
    terrain.cell(foodPosition).setExplored();
    Simulation simulation(std::move(terrain));

    playDays(simulation, 1);
    for (int day = 0; day <= Constants::workerMaturityDays; ++day) {
      simulation.notifyQueenAttacked();
      playDays(simulation, 1);
    }
    auto *worker = dynamic_cast<Worker *>(simulation.ants()[1].get());
    if (worker == nullptr || dynamic_cast<Scout *>(worker) != nullptr) {
      continue;
    }

    const double stockBefore = simulation.foodStock();
    simulation.playTurn();
    check(worker->carriedFood() == 1, "Worker did not take the food");
    simulation.playTurn();
    check(worker->position() == center && worker->carriedFood() == 0,
          "Worker did not come back");
    check(std::abs(simulation.foodStock() - (stockBefore + 1)) < 1e-9,
          "Food was not added to the stock");
    check(simulation.terrain().cell(foodPosition).pheromones() > 0,
          "Worker left no pheromones");
    return;
  }
  check(false, "No seed gave an ordinary worker");
}

void testSearchFollowsStrongestTrail() {
  Terrain terrain(TerrainParameters{7, 7});
  const Position position{4, 3};
  terrain.cell({5, 3}).setPheromones(100);
  terrain.cell({5, 4}).setPheromones(50);
  int strongest = 0;
  for (int i = 0; i < 1000; ++i) {
    if (chooseSearchStep(terrain, position, {0, -1}, allNeighbors(position)) ==
        Position{5, 3}) {
      ++strongest;
    }
  }
  check(strongest > 800, "Worker does not follow the strongest trail");
}

void testSearchKeepsDirectionWithoutTrail() {
  Terrain terrain(TerrainParameters{7, 7});
  const Position position{4, 3};
  check(chooseSearchStep(terrain, position, {1, 1}, allNeighbors(position)) ==
            Position{5, 4},
        "Worker did not keep its direction");
}

void testSearchTurnsBackOnlyWhenTrapped() {
  Terrain terrain(TerrainParameters{7, 7});
  check(chooseSearchStep(terrain, {5, 3}, {1, 0}, {{4, 3}}) == Position{4, 3},
        "Trapped worker did not turn back");
}

void testColonyGrowsWithPopulation() {
  Simulation simulation(Terrain(TerrainParameters{11, 11}));
  playDays(simulation, 60);
  const int population = static_cast<int>(simulation.ants().size()) + 1;
  check(simulation.terrain().colonyCells() == (population + 99) / 100,
        "Colony does not have one cell per 100 individuals");
}

void testQueenDeathEndsSimulation() {
  Simulation simulation(Terrain(TerrainParameters{11, 11}),
                        AntBehaviors{std::make_shared<StarvingEating>(),
                                     std::make_shared<RememberingMovingBehavior>()});
  playDays(simulation, 1);
  check(simulation.finished(), "Starving queen did not die");

  bool threw = false;
  try {
    simulation.playTurn();
  } catch (const std::logic_error &) {
    threw = true;
  }
  check(threw, "Simulation went on after the queen died");
}

void testBirthDistribution() {
  int workers = 0;
  int soldiers = 0;
  int scouts = 0;
  for (int seed = 0; seed < 1000; ++seed) {
    std::srand(seed);
    Simulation simulation(Terrain(TerrainParameters{3, 3}));
    playDays(simulation, 2);
    const Ant *second = simulation.ants()[1].get();
    if (dynamic_cast<const Scout *>(second) != nullptr) {
      ++scouts;
    } else if (dynamic_cast<const Soldier *>(second) != nullptr) {
      ++soldiers;
    } else {
      ++workers;
    }
  }
  check(workers > 750 && workers < 850, "Workers are not 80 % of births");
  check(soldiers > 115 && soldiers < 185, "Soldiers are not 15 % of births");
  check(scouts > 25 && scouts < 75, "Scouts are not 5 % of births");
}
} // namespace

int main() {
  try {
    testFirstDay();
    testFirstAntIsScout();
    testScoutCannotCrossObstacles();
    testWorkerCollectsAndReturnsFood();
    testSearchFollowsStrongestTrail();
    testSearchKeepsDirectionWithoutTrail();
    testSearchTurnsBackOnlyWhenTrapped();
    testColonyGrowsWithPopulation();
    testQueenDeathEndsSimulation();
    testBirthDistribution();
  } catch (const std::exception &error) {
    std::cerr << "Simulation test failed: " << error.what() << '\n';
    return 1;
  }
  return 0;
}
