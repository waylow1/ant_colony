#pragma once
#include "terrain.hpp"
#include <string>
using namespace std;

class Simulation {

private:
  Terrain *terrain;
  string filePath;

public:
  Simulation();
  ~Simulation();
};