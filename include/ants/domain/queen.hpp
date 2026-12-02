#pragma once

#include "ants/domain/ant.hpp"

#include <memory>
#include <vector>

class Queen : public Ant {
public:
    static constexpr int defaultLifeSpan = 3650;

    Queen();
    Queen(int lifeSpan, int age);
    void act() override;
    std::unique_ptr<Ant> spawn();
    std::vector<std::unique_ptr<Ant>> giveBirth();
    void setAttacked() noexcept { attacked_ = true; }
    bool birthBlocked() const noexcept { return birthBlocked_; }

protected:
    double foodConsumption() const noexcept override { return 0.01; }

private:
    bool attacked_ = false;
    bool birthBlocked_ = false;
    bool firstBirth_ = true;
};
