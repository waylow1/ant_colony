#include "ants/domain/scout.hpp"

#include <utility>

Scout::Scout(Position position, AntBehaviors behaviors)
    : Worker(position, std::move(behaviors)) {}

void Scout::act() { advanceDay(); }

void Scout::explore(Position destination) { move(destination); }
