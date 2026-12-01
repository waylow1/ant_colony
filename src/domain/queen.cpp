#include "ants/domain/queen.hpp"
#include "ants/domain/worker.hpp"
#include "ants/domain/soldier.hpp"
#include "ants/domain/scout.hpp"
#include <cstdlib>
#include <ctime>
using namespace std;

Queen::Queen() : life_span_(DEFAULT_QUEEN_LIFE_SPAN), age_(0) {}

Ant Queen::give_birth() {
    srand(time(nullptr));
    int random = rand() % 100;

    if (random < 80) {
        return Worker();
    }
    if (random < 95) {
        return Soldier();
    }
    return Scout();
}

Queen::~Queen() = default;
