#pragma once
#include "ants/domain/behaviors/eating_behavior.hpp"
#include "ants/domain/behaviors/moving_behavior.hpp"

class Ant : public EatingBehavior, public MovingBehavior {
protected:
    int life_span;
    int age;
};
