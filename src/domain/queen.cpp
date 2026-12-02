#include "ants/domain/queen.hpp"
#include <stdexcept>

Queen::Queen() : life_span_(DEFAULT_QUEEN_LIFE_SPAN), age_(0) {}

std::unique_ptr<Ant> Queen::spawn() {
    throw std::logic_error("Queen::spawn is not implemented");
}

Queen::~Queen() = default;
