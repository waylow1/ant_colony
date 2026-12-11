#include "ants/domain/behaviors/standard_behaviors.hpp"
#include "ants/domain/scout.hpp"
#include "ants/domain/slave_master.hpp"
#include "ants/domain/soldier.hpp"
#include "ants/domain/worker.hpp"
#include "ants/simulation/display.hpp"
#include "ants/simulation/simulation.hpp"
#include "ants/simulation/terrain.hpp"

#ifdef ANTS_WITH_SFML
#include "ants/simulation/sfml_display.hpp"
#endif

#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <memory>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {
#ifndef ANTS_WITH_SFML
char antSymbol(const Ant &ant) {
  if (dynamic_cast<const Scout *>(&ant)) {
    return 'E';
  }
  if (dynamic_cast<const Soldier *>(&ant)) {
    return 'S';
  }
  if (dynamic_cast<const Worker *>(&ant)) {
    return 'O';
  }
  if (dynamic_cast<const SlaveMaster *>(&ant)) {
    return 'X';
  }
  throw std::logic_error("Type de fourmi inconnu");
}
#endif
} 

int main() {
  try {
    TerrainParameters parameters;
    const auto seed = static_cast<std::uint32_t>(std::random_device{}());
    constexpr int hours = Constants::queenLifeDays * Constants::hoursPerDay;

    std::srand(seed);
    Terrain terrain(parameters);
    terrain.generate();
    AntBehaviors behaviors{std::make_shared<StandardEatingBehavior>(),
                           std::make_shared<RememberingMovingBehavior>()};
    Simulation simulation(std::move(terrain), std::move(behaviors));

#ifndef ANTS_WITH_SFML
      std::cout << "Graine : " << seed << '\n';
      std::cout << "C colonie | $ nourriture | # obstacle | . libre | @ colonie occupée\n"
                   "R reine | E éclaireuse | O ouvrière | S soldat | X esclavagiste"
                   " | * types mélangés\n"
                   "Un symbole peut représenter plusieurs cases ou fourmis.\n";
      std::cout << "Début : 1 reine | nourriture : "
                << simulation.foodStock() << '\n';
      Display{}.render(simulation.terrain(), std::cout, 76, 32,
                       {{simulation.queen().position(), 'R'}});
#else
    std::cout << "Graine : " << seed << '\n';
#endif

    const auto reportDay = [&]() {
      if (simulation.hours() % Constants::hoursPerDay == 0) {
        std::cout << "Jour " << simulation.hours() / Constants::hoursPerDay
                  << " | fourmis : "
                  << simulation.ants().size() + (simulation.queen().alive() ? 1 : 0)
                  << " | larves : " << simulation.larvae()
                  << " | nourriture : " << std::fixed << std::setprecision(3)
                  << simulation.foodStock() << '\n';
      }
    };
#ifdef ANTS_WITH_SFML
      SfmlDisplay{}.run(simulation, hours, reportDay);
#else
      while (simulation.hours() < hours && !simulation.finished()) {
        simulation.playTurn();
        reportDay();
      }
#endif

#ifndef ANTS_WITH_SFML
    int scouts = 0;
    int workers = 0;
    int soldiers = 0;
    int slavers = 0;
    std::vector<DisplayAnt> ants;
    if (simulation.queen().alive()) {
      ants.push_back({simulation.queen().position(), 'R'});
    }
    for (const auto &ant : simulation.ants()) {
      const char symbol = antSymbol(*ant);
      ants.push_back({ant->position(), symbol});
      if (symbol == 'E') {
        ++scouts;
      } else if (symbol == 'O') {
        ++workers;
      } else if (symbol == 'S') {
        ++soldiers;
      } else {
        ++slavers;
      }
    }
    std::cout << "État après " << simulation.hours() << " h"
              << (simulation.finished() ? " : la reine est morte\n" : "\n");
    std::cout << "R : " << (simulation.queen().alive() ? 1 : 0)
              << " | E : " << scouts << " | O : " << workers
              << " | S : " << soldiers << " | X : " << slavers
              << " | larves : " << simulation.larvae() << '\n';
    Display{}.render(simulation.terrain(), std::cout, 76, 32, ants);
#else
    std::cout << "État après " << simulation.hours() << " h"
              << (simulation.finished() ? " : la reine est morte\n" : "\n");
#endif
    return 0;
  } catch (const std::exception &error) {
    std::cerr << "Erreur : " << error.what() << '\n';
    return 1;
  }
}