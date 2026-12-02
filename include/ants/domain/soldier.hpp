#pragma once
#include "ants/domain/ant.hpp"

class SlaveMaster;

class Soldier : public Ant {
public:
    explicit Soldier(Position position = {});
    void act() override;
    bool attack(SlaveMaster& slaver);

private:
    bool attackedThisDay_ = false;
};
