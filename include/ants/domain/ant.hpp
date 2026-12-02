#pragma once

#include "ants/domain/behaviors/eating_behavior.hpp"
#include "ants/domain/behaviors/moving_behavior.hpp"

#include <vector>

class Ant : public EatingBehavior, public MovingBehavior {
public:
    explicit Ant(int lifeSpan = 365, int age = 0, Position position = {});
    ~Ant() override = default;

    virtual void act() = 0;
    void eat(double& foodStock) override;
    void move(Position destination) override;
    virtual void die() noexcept;

    int age() const noexcept { return age_; }
    int lifeSpan() const noexcept { return lifeSpan_; }
    bool alive() const noexcept { return alive_; }
    Position position() const noexcept { return position_; }
    const std::vector<Position>& memory() const noexcept { return memory_; }

protected:
    void advanceDay();
    void requireAlive() const;
    virtual double foodConsumption() const noexcept { return 0.001; }

private:
    Position position_;
    int age_;
    int lifeSpan_;
    bool alive_;
    std::vector<Position> memory_;
};
