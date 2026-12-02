#include "ants/domain/queen.hpp"
#include "ants/domain/scout.hpp"
#include "ants/domain/slave_master.hpp"
#include "ants/domain/soldier.hpp"
#include "ants/domain/worker.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
void check(bool value, const char* message) {
    if (!value) {
        throw std::runtime_error(message);
    }
}

void testQueen() {
    std::srand(123);
    Queen queen;
    queen.move({3, 4});
    double food = 1;
    queen.eat(food);
    check(std::abs(food - 0.99) < 1e-9, "Queen food consumption");
    auto births = queen.giveBirth();
    check(births.size() == 2 && dynamic_cast<Scout*>(births[0].get()), "First scout birth");
    check(births[0]->position() == queen.position(), "Birth position");
    queen.setAttacked();
    queen.act();
    check(queen.birthBlocked(), "Attack did not block birth");
    bool threw = false;
    try {
        queen.giveBirth();
    } catch (const std::logic_error&) {
        threw = true;
    }
    check(threw, "Blocked birth succeeded");
    queen.act();
    check(!queen.birthBlocked() && queen.giveBirth().size() == 2, "Birth did not resume");
    Queen oldQueen(2, 1);
    oldQueen.act();
    check(!oldQueen.alive(), "Queen lifespan");
}

void testWorkers() {
    Worker worker;
    check(!worker.major(), "New worker is major");
    for (int i = 0; i < 15; ++i) {
        worker.act();
    }
    check(worker.major(), "Worker did not become major");
    worker.move({1, 0});
    check(worker.memory().size() == 1 && worker.memory()[0] == Position{}, "Path memory");
    int available = 2;
    worker.takeFood(available);
    check(available == 1 && worker.carriedFood() == 1, "Taking food");
    check(worker.dropPheromone() == 1.0 && worker.dropPheromone() == 0.99,
          "Pheromone reserve");
    double stock = 0;
    worker.bringBackFood(stock);
    check(stock == 1 && worker.carriedFood() == 0 && worker.pheromoneReserve() == 100,
          "Returning food");
    worker.takeFood(available);
    for (double invalid : {-1.0, std::numeric_limits<double>::infinity(),
                           std::numeric_limits<double>::quiet_NaN()}) {
        bool threw = false;
        try {
            worker.bringBackFood(invalid);
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        check(threw && worker.carriedFood() == 1, "Invalid food stock accepted");
    }
    Scout scout;
    scout.act();
    check(!scout.major(), "Scout became major too early");
    scout.act();
    check(scout.major(), "Scout did not become major");
    const Worker& scoutAsWorker = scout;
    check(scoutAsWorker.major(), "Scout maturity is not polymorphic");
    scout.explore({1, 1});
    check(scout.position() == Position{1, 1}, "Scout movement");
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
    check(!soldier.attack(other) && other.alive(), "Soldier attacked twice in a day");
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
    } catch (const std::logic_error&) {
        threw = true;
    }
    check(threw, "Dead ant acted");
}
}

int main() {
    try {
        testQueen();
        testWorkers();
        testSoldierAndSlaver();
        testLifespanAndFood();
    } catch (const std::exception& error) {
        std::cerr << "Ant test failed: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
