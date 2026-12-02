#pragma once
#include "ants/domain/ant.hpp"

class SlaveMaster : public Ant {
public:
    explicit SlaveMaster(Position position = {});
    void act() override;
    void eat(double& foodStock) override;
    void stealLarvae(int& availableLarvae);
    int larvae() const noexcept { return larvae_; }
    int daysWithoutFood() const noexcept { return daysWithoutFood_; }

private:
    int larvae_ = 0;
    int daysWithoutFood_ = 0;
};
