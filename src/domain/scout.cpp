#include "ants/domain/scout.hpp"

Scout::Scout(Position position) : Worker(position) {}

void Scout::act() {
    advanceDay();
}

void Scout::explore(Position destination) {
    move(destination);
}
