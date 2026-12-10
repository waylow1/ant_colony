#include "ants/domain/scout.hpp"
#include "ants/domain/soldier.hpp"
#include "ants/simulation/simulation.hpp"

#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <typeinfo>
#include <utility>

namespace {
class CountingEating : public EatingBehavior {
public:
  bool eat(double &food, double amount, int &) const override {
    ++calls;
    food -= amount;
    return true;
  }
  mutable int calls = 0;
};

class CountingMoving : public MovingBehavior {
public:
  void move(Position &position, std::vector<Position> &memory,
            Position destination) const override {
    ++calls;
    memory.push_back(position);
    position = destination;
  }
  mutable int calls = 0;
};

void check(bool value, const char *message) {
  if (!value) {
    throw std::runtime_error(message);
  }
}

void testFirstDays() {
  std::srand(42);
  Simulation simulation(Terrain(TerrainParameters{11, 11}));
  check(simulation.queen().position() == Position{5, 5}, "Queen position");
  check(simulation.terrain().cell({5, 5}).explored(), "Colony not explored");

  for (int hour = 0; hour < 23; ++hour) {
    simulation.playTurn();
  }
  check(simulation.ants().empty(), "Ants born before one day");
  check(simulation.larvae() == 0, "Larvae before first day");
  check(simulation.foodStock() == 2, "Food consumed before one day");

  simulation.playTurn();
  check(simulation.ants().empty(), "Larvae hatched on laying day");
  check(simulation.larvae() == 2, "Queen did not lay two larvae");
  check(std::abs(simulation.foodStock() - 1.99) < 1e-9, "Queen food");

  for (int hour = 0; hour < 23; ++hour) {
    simulation.playTurn();
  }
  check(simulation.larvae() == 2 && simulation.ants().empty(),
        "Larvae hatched before one day");
  simulation.playTurn();
  check(simulation.ants().size() == 2, "Larvae did not hatch after one day");
  check(simulation.larvae() == 2, "Second clutch missing");
  check(dynamic_cast<const Scout *>(simulation.ants()[0].get()) != nullptr,
        "First ant is not a scout");
  check(simulation.ants()[0]->age() == 0, "Newborn has incorrect age");
  check(std::abs(simulation.foodStock() - 1.98) < 1e-9,
        "Larvae consumed food before hatching");
  check(simulation.ants()[0]->position() == Position{5, 5}, "Birth position");

  for (int hour = 0; hour < 24; ++hour) {
    simulation.playTurn();
  }
  check(simulation.ants()[0]->position() == Position{5, 5},
        "Scout moved before reaching maturity");
  check(simulation.ants().size() == 4 && simulation.larvae() == 2,
        "Third-day hatch or clutch is incorrect");
  check(std::abs(simulation.foodStock() - 1.968) < 1e-9,
        "Wrong food consumption after three days");
  for (int hour = 0; hour < 24; ++hour) {
    simulation.playTurn();
  }
  check(simulation.ants()[0]->position() == Position{5, 5},
        "Scout moved before reaching maturity");
  simulation.playTurn();
  const Position scoutPosition = simulation.ants()[0]->position();
  check(scoutPosition != Position{5, 5}, "Scout did not move");
  check(simulation.terrain().cell(scoutPosition).explored(),
        "Scout did not explore destination");
  check(simulation.ants().size() == 6 && simulation.larvae() == 2,
        "Fourth-day hatch or clutch is incorrect");
  check(std::abs(simulation.foodStock() - 1.954) < 1e-9,
        "Wrong food consumption after four days");
}

void testScoutsCannotCrossObstacles() {
  std::srand(42);
  Terrain terrain(TerrainParameters{11, 11});
  for (Position position : {Position{4, 5}, Position{6, 5},
                            Position{5, 4}, Position{5, 6},
                            Position{4, 4}, Position{6, 4},
                            Position{4, 6}, Position{6, 6}}) {
    terrain.cell(position).setType(CellType::OBSTACLE);
  }
  Simulation simulation(std::move(terrain));
  for (int hour = 0; hour < 120; ++hour) {
    simulation.playTurn();
  }
  check(simulation.ants()[0]->position() == Position{5, 5},
        "Scout crossed an obstacle");
}

void testScoutCanMoveInAllEightDirections() {
  const std::array<Position, 8> neighbors = {
      Position{4, 5}, Position{6, 5}, Position{5, 4}, Position{5, 6},
      Position{4, 4}, Position{6, 4}, Position{4, 6}, Position{6, 6}};

  for (Position open : neighbors) {
    std::srand(42);
    Terrain terrain(TerrainParameters{11, 11});
    for (Position neighbor : neighbors) {
      if (neighbor != open) {
        terrain.cell(neighbor).setType(CellType::OBSTACLE);
      }
    }

    Simulation simulation(std::move(terrain));
    for (int hour = 0; hour < 97; ++hour) {
      simulation.playTurn();
    }
    check(simulation.ants()[0]->position() == open,
          "Scout could not move to an open neighboring cell");
    check(simulation.terrain().cell(open).explored(),
          "Scout did not explore the neighboring cell");
  }
}

void testAttackBlocksLayingButNotExistingLarvae() {
  std::srand(42);
  Simulation simulation(Terrain(TerrainParameters{11, 11}));
  for (int hour = 0; hour < 24; ++hour) {
    simulation.playTurn();
  }
  check(simulation.larvae() == 2, "First larvae missing");
  simulation.notifyQueenAttacked();

  for (int hour = 0; hour < 24; ++hour) {
    simulation.playTurn();
  }
  check(simulation.ants().size() == 2,
        "Attack prevented previous larvae from hatching");
  check(simulation.larvae() == 0, "Attacked queen laid larvae");
  check(!simulation.queen().canLayLarvae(), "Laying was not blocked");

  for (int hour = 0; hour < 24; ++hour) {
    simulation.playTurn();
  }
  check(simulation.ants().size() == 2, "Unexpected ants after blocked laying");
  check(simulation.larvae() == 2, "Laying did not resume the next day");

  for (int hour = 0; hour < 24; ++hour) {
    simulation.playTurn();
  }
  check(simulation.ants().size() == 4, "New larvae did not hatch");
}

void testQueenDeathStopsLayingAndHatching() {
  std::srand(17);
  Simulation simulation(Terrain(TerrainParameters{11, 11}));
  for (int hour = 0; hour < 24; ++hour) {
    simulation.playTurn();
  }
  check(simulation.larvae() == 2, "First larvae missing");
  while (!simulation.finished() && simulation.hours() < 24 * 200) {
    simulation.playTurn();
  }
  check(simulation.finished(), "Queen did not starve");
  check(simulation.larvae() == 2,
        "Existing larvae changed on the day the queen died");
  check(!simulation.queen().canLayLarvae(), "Dead queen can lay larvae");
}

void testQueenDeathStopsSimulation() {
  std::srand(17);
  Simulation simulation(Terrain(TerrainParameters{11, 11}));
  while (!simulation.finished() && simulation.hours() < 24 * 200) {
    simulation.playTurn();
  }

  check(simulation.finished(), "Queen did not starve");
  bool threw = false;
  try {
    simulation.playTurn();
  } catch (const std::logic_error &) {
    threw = true;
  }
  check(threw, "Simulation continued after queen died");
}

void testSimulationInjectsBehaviors() {
  std::srand(42);
  auto eating = std::make_shared<CountingEating>();
  auto moving = std::make_shared<CountingMoving>();
  Simulation simulation(Terrain(TerrainParameters{11, 11}),
                        AntBehaviors{eating, moving});
  check(moving->calls == 1, "Queen did not use injected movement");
  for (int hour = 0; hour < 24 * 3; ++hour) {
    simulation.playTurn();
  }
  check(eating->calls == 5,
        "Queen and newborns did not use injected eating behavior");
  for (int hour = 0; hour < 25; ++hour) {
    simulation.playTurn();
  }
  check(moving->calls > 1, "Scout did not use injected movement");
}

void testSeedAndBirthDistribution() {
  int workers = 0;
  int soldiers = 0;
  int scouts = 0;
  for (int seed = 0; seed < 1000; ++seed) {
    std::srand(seed);
    Simulation simulation(Terrain(TerrainParameters{3, 3}));
    for (int hour = 0; hour < 48; ++hour) {
      simulation.playTurn();
    }

    check(dynamic_cast<const Scout *>(simulation.ants()[0].get()) != nullptr,
          "First ant is not a scout");
    const Ant *second = simulation.ants()[1].get();
    if (dynamic_cast<const Scout *>(second)) {
      ++scouts;
    } else if (dynamic_cast<const Soldier *>(second)) {
      ++soldiers;
    } else {
      check(dynamic_cast<const Worker *>(second) != nullptr,
            "Unexpected ant type");
      ++workers;
    }
  }
  check(workers >= 750 && workers <= 850, "Worker distribution");
  check(soldiers >= 115 && soldiers <= 185, "Soldier distribution");
  check(scouts >= 25 && scouts <= 75, "Scout distribution");

  std::srand(123);
  Simulation first(Terrain(TerrainParameters{3, 3}));
  for (int hour = 0; hour < 72; ++hour) {
    first.playTurn();
  }
  std::srand(123);
  Simulation second(Terrain(TerrainParameters{3, 3}));
  for (int hour = 0; hour < 72; ++hour) {
    second.playTurn();
  }
  for (std::size_t index = 0; index < first.ants().size(); ++index) {
    check(typeid(*first.ants()[index]) == typeid(*second.ants()[index]),
          "Equal seeds gave different ant types");
  }
}
} // namespace

int main() {
  try {
    testFirstDays();
    testScoutsCannotCrossObstacles();
    testScoutCanMoveInAllEightDirections();
    testAttackBlocksLayingButNotExistingLarvae();
    testQueenDeathStopsLayingAndHatching();
    testQueenDeathStopsSimulation();
    testSimulationInjectsBehaviors();
    testSeedAndBirthDistribution();
  } catch (const std::exception &error) {
    std::cerr << "Simulation test failed: " << error.what() << '\n';
    return 1;
  }
  return 0;
}
