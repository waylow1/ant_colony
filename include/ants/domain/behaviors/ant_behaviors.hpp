#pragma once

#include "ants/domain/behaviors/eating_behavior.hpp"
#include "ants/domain/behaviors/moving_behavior.hpp"

#include <memory>

struct AntBehaviors {
  std::shared_ptr<const EatingBehavior> eating;
  std::shared_ptr<const MovingBehavior> moving;
};

AntBehaviors defaultAntBehaviors();
AntBehaviors slaveAntBehaviors();
