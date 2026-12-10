#include "ants/domain/soldier.hpp"
#include "ants/domain/slave_master.hpp"

#include <utility>

Soldier::Soldier(Position position, AntBehaviors behaviors)
    : Ant(Constants::antLifeDays, 0, position, std::move(behaviors)) {}

void Soldier::act() {
  advanceDay();
  attackedThisDay_ = false;
}

bool Soldier::attack(SlaveMaster &slaver) {
  requireAlive();
  if (attackedThisDay_ || !slaver.alive() || position() != slaver.position()) {
    return false;
  }
  slaver.die();
  attackedThisDay_ = true;
  return true;
}
