#include "ants/domain/queen.hpp"
#include "ants/domain/scout.hpp"
#include "ants/domain/slave_master.hpp"
#include "ants/domain/soldier.hpp"
#include "ants/domain/worker.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {
void check(bool value, const char *message) {
  if (!value) {
    throw std::runtime_error(message);
  }
}

bool near(double value, double expected) {
  return std::abs(value - expected) < 1e-9;
}

void testQueenEats() {
  Queen queen;
  double food = 1;
  queen.eat(food);
  check(near(food, 1 - Constants::queenDailyFood), "Queen did not eat");
}

void testQueenLaysTwoLarvaePerDay() {
  Queen queen;
  check(queen.layLarvae() == 2, "Queen did not lay two larvae");
  check(queen.layLarvae() == 0, "Queen laid twice in one day");
}

void testAttackedQueenSkipsOneDay() {
  Queen queen;
  queen.setAttacked();
  queen.act();
  check(queen.layLarvae() == 0, "Attacked queen laid larvae");
  queen.act();
  check(queen.layLarvae() == 2, "Queen did not lay again");
}

void testWorkerBecomesMajor() {
  Worker worker;
  for (int day = 0; day < Constants::workerMaturityDays; ++day) {
    check(!worker.major(), "Worker became major too early");
    worker.act();
  }
  check(worker.major(), "Worker did not become major");
}

void testScoutBecomesMajor() {
  Scout scout;
  scout.act();
  check(!scout.major(), "Scout became major too early");
  scout.act();
  check(scout.major(), "Scout did not become major");
}

void testWorkerCarriesFood() {
  Worker worker;
  int available = 2;
  worker.takeFood(available);
  check(available == 1 && worker.carriedFood() == 1, "Worker did not take food");

  double stock = 0;
  worker.bringBackFood(stock);
  check(stock == 1 && worker.carriedFood() == 0, "Worker did not bring food back");
}

void testPheromoneDosesGetSmaller() {
  Worker worker;
  const double first = worker.dropPheromone();
  const double second = worker.dropPheromone();
  check(near(first, Constants::workerPheromoneReserve *
                        Constants::pheromoneDropRatio),
        "Wrong first pheromone dose");
  check(second < first && second > 0, "Doses do not get smaller");

  double stock = 0;
  worker.bringBackFood(stock);
  check(worker.pheromoneReserve() == Constants::workerPheromoneReserve,
        "Reserve was not refilled in the colony");
}

void testWorkerReturnsAlongItsPath() {
  Worker worker({0, 0});
  worker.search({1, 0});
  worker.search({2, 0});
  worker.returnStep();
  check(worker.position() == Position{1, 0}, "Wrong return step");
  worker.returnStep();
  check(worker.position() == Position{0, 0}, "Worker did not get back");
}

void testSoldierKillsSlaver() {
  Soldier soldier({1, 0});
  SlaveMaster slaver({1, 0});
  check(soldier.attack(slaver) && !slaver.alive(), "Soldier did not kill");
}

void testSlaverStealsTwoLarvae() {
  SlaveMaster slaver;
  int larvae = 3;
  slaver.stealLarvae(larvae);
  check(slaver.larvae() == 2 && larvae == 1, "Slaver did not steal two larvae");
}

void testSlaverStarves() {
  SlaveMaster slaver;
  double food = 0;
  for (int day = 0; day < Constants::slaveDaysWithoutFood; ++day) {
    slaver.eat(food);
  }
  check(!slaver.alive(), "Slaver did not starve");
}

void testAntDiesOfOldAge() {
  Worker worker;
  for (int day = 0; day < Constants::antLifeDays; ++day) {
    worker.act();
  }
  check(!worker.alive(), "Worker did not die of old age");
}
} // namespace

int main() {
  try {
    testQueenEats();
    testQueenLaysTwoLarvaePerDay();
    testAttackedQueenSkipsOneDay();
    testWorkerBecomesMajor();
    testScoutBecomesMajor();
    testWorkerCarriesFood();
    testPheromoneDosesGetSmaller();
    testWorkerReturnsAlongItsPath();
    testSoldierKillsSlaver();
    testSlaverStealsTwoLarvae();
    testSlaverStarves();
    testAntDiesOfOldAge();
  } catch (const std::exception &error) {
    std::cerr << "Ant test failed: " << error.what() << '\n';
    return 1;
  }
  return 0;
}
