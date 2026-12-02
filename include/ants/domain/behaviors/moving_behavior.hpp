#pragma once

#include "ants/simulation/position.hpp"

class MovingBehavior {
public:
    virtual ~MovingBehavior() = default;
    virtual void move(Position destination) = 0;
};
