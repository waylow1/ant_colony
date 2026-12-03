#pragma once
#include "ants/simulation/cell.hpp"
#include <list>

using namespace std;

class Colony {
public:
  Colony(int x, int y) : x(x), y(y) {}

private:
  int x;
  int y;
  double foodStock = 2;
  list<Cell> cells;
};