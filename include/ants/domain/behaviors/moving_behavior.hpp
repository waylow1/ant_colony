#pragma once

class MovingBehavior {
public:
    virtual ~MovingBehavior() = default;
    virtual void move() = 0;
};
