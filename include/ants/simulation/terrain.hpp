#pragma once
#include "cell.hpp"

#define DEFAULT_TERRAIN_WIDTH 211
#define DEFAULT_TERRAIN_HEIGHT 201

class Terrain {

private:
  int width;
  int height;
  Cell **cells;

public:
  Terrain(int w = DEFAULT_TERRAIN_WIDTH, int h = DEFAULT_TERRAIN_HEIGHT);
  ~Terrain();
  void generate();
  void evaporateAndDiffusePheromones();
  Cell *getCell(int x, int y);
};