#include "ants/domain/queen.hpp"
#include "ants/domain/scout.hpp"
#include "ants/domain/slave_master.hpp"
#include "ants/domain/soldier.hpp"
#include "ants/domain/worker.hpp"

#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
class TestEatingBehavior : public EatingBehavior {
public:
  bool eat(double &foodStock, double amount, int &daysWithoutFood) const override {
    ++calls;
    lastAmount = amount;
    foodStock -= amount;
    daysWithoutFood = 0;
    return true;
  }
  mutable int calls = 0;
  mutable double lastAmount = 0;
};

class TestMovingBehavior : public MovingBehavior {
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

void testQueen() {
  Queen queen;
  queen.move({3, 4});
  double food = 1;
  queen.eat(food);
  check(std::abs(food - 0.99) < 1e-9, "Queen food consumption");
  check(queen.canLayLarvae(), "Queen cannot initially lay larvae");
  check(queen.layLarvae() == 2, "Queen did not lay two larvae");
  check(!queen.canLayLarvae() && queen.layLarvae() == 0,
        "Queen laid twice in one day");
  queen.setAttacked();
  queen.act();
  check(!queen.canLayLarvae(), "Attack did not block laying");
  check(queen.layLarvae() == 0, "Attacked queen laid larvae");
  queen.act();
  check(queen.canLayLarvae(), "Laying did not resume");
  check(queen.layLarvae() == 2, "Queen did not resume laying");
  Queen oldQueen(2, 1);
  oldQueen.act();
  check(!oldQueen.alive(), "Queen lifespan");
  check(!oldQueen.canLayLarvae(), "Dead queen can lay larvae");
  bool threw = false;
  try {
    static_cast<void>(oldQueen.layLarvae());
  } catch (const std::logic_error &) {
    threw = true;
  }
  check(threw, "Dead queen laid larvae");
}

void testWorkers() {
  Worker worker;
  check(!worker.major(), "New worker is major");
  for (int i = 0; i < 15; ++i) {
    worker.act();
  }
  check(worker.major(), "Worker did not become major");
  worker.move({1, 0});
  check(worker.memory().size() == 1 && worker.memory()[0] == Position{},
        "Path memory");
  int available = 2;
  worker.takeFood(available);
  check(available == 1 && worker.carriedFood() == 1, "Taking food");
  check(worker.pheromoneReserve() == 500, "Initial pheromone reserve");
  check(worker.dropPheromone() == 1.0 && worker.dropPheromone() == 0.998,
        "Pheromone reserve");
  double stock = 0;
  worker.bringBackFood(stock);
  check(stock == 1 && worker.carriedFood() == 0 &&
            worker.pheromoneReserve() == 500,
        "Returning food");
  double previousDose = 2.0;
  for (int i = 0; i < 500; ++i) {
    const double dose = worker.dropPheromone();
    check(dose > 0 && dose < previousDose, "Pheromone dose did not decrease");
    previousDose = dose;
  }
  check(worker.dropPheromone() == 0 && worker.pheromoneReserve() == 0,
        "Pheromone reserve did not run out");
  worker.takeFood(available);
  for (double invalid : {-1.0, std::numeric_limits<double>::infinity(),
                         std::numeric_limits<double>::quiet_NaN()}) {
    bool threw = false;
    try {
      worker.bringBackFood(invalid);
    } catch (const std::invalid_argument &) {
      threw = true;
    }
    check(threw && worker.carriedFood() == 1, "Invalid food stock accepted");
  }
  Scout scout;
  scout.act();
  check(!scout.major(), "Scout became major too early");
  scout.act();
  check(scout.major(), "Scout did not become major");
  const Worker &scoutAsWorker = scout;
  check(scoutAsWorker.major(), "Scout maturity is not polymorphic");
  scout.explore({1, 1});
  check(scout.position() == Position{1, 1}, "Scout movement");
}

void testWorkerReturnPath() {
  Worker worker({0, 0});
  worker.search({1, 0});
  worker.search({2, 0});
  worker.search({1, 0});
  worker.search({1, 1});
  check(worker.previousPosition() == Position{1, 0}, "Wrong return step");
  worker.returnStep();
  check(worker.position() == Position{1, 0}, "Worker did not return");
  worker.returnStep();
  check(worker.position() == Position{0, 0}, "Worker did not return to start");
  bool threw = false;
  try {
    worker.returnStep();
  } catch (const std::logic_error &) {
    threw = true;
  }
  check(threw, "Worker returned without a path");

  int food = 1;
  worker.takeFood(food);
  worker.die();
  check(worker.dropFood() == 1 && worker.carriedFood() == 0,
        "Dead worker did not drop carried food");
}

void testSoldierAndSlaver() {
  Soldier soldier;
  SlaveMaster slaver({1, 0});
  check(!soldier.attack(slaver), "Soldier attacked from another cell");
  int larvae = 3;
  slaver.stealLarvae(larvae);
  check(slaver.larvae() == 2 && larvae == 1, "Stealing larvae");
  soldier.move({1, 0});
  check(soldier.attack(slaver) && !slaver.alive(), "Soldier attack");
  SlaveMaster other({1, 0});
  check(!soldier.attack(other) && other.alive(),
        "Soldier attacked twice in a day");
  soldier.act();
  check(soldier.attack(other), "Soldier cannot attack on the next day");

  SlaveMaster hungry;
  double food = 0;
  for (int i = 0; i < 9; ++i) {
    hungry.eat(food);
  }
  check(hungry.alive(), "Slaver died too early");
  food = 0.001;
  hungry.eat(food);
  check(hungry.daysWithoutFood() == 0, "Feeding did not reset hunger");
  for (int i = 0; i < 10; ++i) {
    hungry.eat(food);
  }
  check(!hungry.alive(), "Slaver did not starve");

  const AntBehaviors shared = slaveAntBehaviors();
  SlaveMaster first({}, shared);
  SlaveMaster second({}, shared);
  first.eat(food);
  check(first.daysWithoutFood() == 1 && second.daysWithoutFood() == 0,
        "Hunger state was shared between ants");
}

void testLifespanAndFood() {
  Worker worker;
  double food = 0;
  worker.eat(food);
  check(!worker.alive(), "Worker did not starve");
  Worker oldWorker;
  for (int i = 0; i < 365; ++i) {
    oldWorker.act();
  }

  check(!oldWorker.alive() && oldWorker.age() == 365, "Worker lifespan");
  bool threw = false;
  try {
    oldWorker.act();
  } catch (const std::logic_error &) {
    threw = true;
  }
  check(threw, "Dead ant acted");
}

void testInjectedBehaviors() {
  auto eating = std::make_shared<TestEatingBehavior>();
  auto moving = std::make_shared<TestMovingBehavior>();
  Queen queen(AntBehaviors{eating, moving});
  queen.move({3, 4});
  double food = 1;
  queen.eat(food);
  check(moving->calls == 1 && eating->calls == 1,
        "Queen did not use injected behaviors");
  check(std::abs(eating->lastAmount - 0.01) < 1e-9,
        "Queen consumption not passed to behavior");

  Worker worker({3, 4}, AntBehaviors{eating, moving});
  worker.move({4, 4});
  worker.eat(food);
  check(moving->calls == 2 && eating->calls == 2,
        "Worker did not use injected behaviors");
  check(std::abs(eating->lastAmount - 0.001) < 1e-9,
        "Worker consumption not passed to behavior");

  bool threw = false;
  try {
    Worker invalid({}, AntBehaviors{nullptr, moving});
  } catch (const std::invalid_argument &) {
    threw = true;
  }
  check(threw, "Null behavior accepted");
  threw = false;
  try {
    Worker invalid({}, AntBehaviors{eating, nullptr});
  } catch (const std::invalid_argument &) {
    threw = true;
  }
  check(threw, "Null movement behavior accepted");
}
} // namespace

int main() {
  try {
    testQueen();
    testWorkers();
    testWorkerReturnPath();
    testSoldierAndSlaver();
    testLifespanAndFood();
    testInjectedBehaviors();
  } catch (const std::exception &error) {
    std::cerr << "Ant test failed: " << error.what() << '\n';
    return 1;
  }
  return 0;
}
