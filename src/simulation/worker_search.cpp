#include "ants/simulation/worker_search.hpp"

#include "ants/constants.hpp"

#include <algorithm>
#include <cstdlib>
#include <stdexcept>

Position chooseSearchStep(const Terrain &terrain, Position position,
                          Position direction,
                          const std::vector<Position> &candidates,
                          const std::vector<Position> &visited) {
  if (candidates.empty()) {
    throw std::invalid_argument("A worker needs a cell to move to");
  }

  bool found = false;
  Position strongest;
  for (Position candidate : candidates) {
    const bool wasVisited =
        std::find(visited.begin(), visited.end(), candidate) != visited.end();
    if (!wasVisited &&
        (!found || terrain.cell(candidate).pheromones() >
                       terrain.cell(strongest).pheromones())) {
      found = true;
      strongest = candidate;
    }
  }
  if (found && terrain.cell(strongest).pheromones() >
                   terrain.cell(position).pheromones()) {
    if (std::rand() % Constants::percent < Constants::followPheromonePercent) {
      return strongest;
    }
    return candidates[std::rand() % candidates.size()];
  }

  const Position ahead{position.x + direction.x, position.y + direction.y};
  if (std::find(candidates.begin(), candidates.end(), ahead) !=
      candidates.end()) {
    return ahead;
  }

  const Position behind{position.x - direction.x, position.y - direction.y};
  std::vector<Position> notBack;
  for (Position candidate : candidates) {
    if (candidate != behind) {
      notBack.push_back(candidate);
    }
  }
  if (notBack.empty()) {
    return behind;
  }
  return notBack[std::rand() % notBack.size()];
}
