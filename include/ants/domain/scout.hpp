#pragma once
#include "ants/domain/worker.hpp"

class Scout : public Worker {
public:
  explicit Scout(Position position = {},
                 AntBehaviors behaviors = defaultAntBehaviors());
  void act() override;
  bool major() const noexcept override { return age() >= 2; }
  void explore(Position destination);
};
