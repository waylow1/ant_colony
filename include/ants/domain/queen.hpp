#pragma once
#include "ants/domain/ant.hpp"
#include <memory>

#define DEFAULT_QUEEN_LIFE_SPAN 87600

class Queen {
private:
    int life_span_;
    int age_;

public:
    Queen();
    Queen(int life_span, int age);
    std::unique_ptr<Ant> spawn();
    ~Queen();
};
