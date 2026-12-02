#include "ants/domain/queen.hpp"

#include "ants/domain/scout.hpp"
#include "ants/domain/soldier.hpp"
#include "ants/domain/worker.hpp"

#include <cstdlib>
#include <stdexcept>
using namespace std;

Queen::Queen() : Ant(defaultLifeSpan) {}

Queen::Queen(int lifeSpan, int age) : Ant(lifeSpan, age) {}

void Queen::act() {
    requireAlive();
    birthBlocked_ = attacked_;
    attacked_ = false;
    advanceDay();
}

unique_ptr<Ant> Queen::spawn() {
    requireAlive();
    if (birthBlocked_) {
        throw logic_error("Queen cannot give birth after an attack");
    }
    if (firstBirth_) {
        firstBirth_ = false;
        return make_unique<Scout>(position());
    }
    const int choice = rand() % 100;
    if (choice < 80) {
        return make_unique<Worker>(position());
    }
    if (choice < 95) {
        return make_unique<Soldier>(position());
    }
    return make_unique<Scout>(position());
}

vector<unique_ptr<Ant>> Queen::giveBirth() {
    requireAlive();
    if (birthBlocked_) {
        throw logic_error("Queen cannot give birth after an attack");
    }
    vector<unique_ptr<Ant>> offspring;
    offspring.reserve(2);
    offspring.push_back(spawn());
    offspring.push_back(spawn());
    return offspring;
}
