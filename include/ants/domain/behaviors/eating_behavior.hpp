#pragma once

class EatingBehavior {
public:
    virtual ~EatingBehavior() = default;
    virtual void eat(double& foodStock) = 0;
};
