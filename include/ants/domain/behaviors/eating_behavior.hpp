#pragma once

class EatingBehavior {
public:
  virtual ~EatingBehavior() = default;
  virtual bool eat(double &foodStock, double amount,
                   int &daysWithoutFood) const = 0;
};
