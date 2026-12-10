#include "ants/domain/behaviors/standard_behaviors.hpp"
#include "ants/domain/scout.hpp"
#include "ants/domain/slave_master.hpp"
#include "ants/domain/soldier.hpp"
#include "ants/domain/worker.hpp"
#include "ants/simulation/display.hpp"
#include "ants/simulation/simulation.hpp"
#include "ants/simulation/terrain.hpp"

#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
std::uint32_t parseNumber(const std::string &value, const std::string &option,
                          std::uint32_t maximum) {
  std::size_t length = 0;
  const long long number = std::stoll(value, &length);
  if (length != value.size() || number < 0 || number > maximum) {
    throw std::invalid_argument("Invalid value for " + option);
  }
  return static_cast<std::uint32_t>(number);
}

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
} 

int main(int argc, char *argv[]) {
  try {
    TerrainParameters parameters;
    std::uint32_t seed = 0;
    bool seedProvided = false;
    int hours = 30 * Constants::hoursPerDay;

    for (int index = 1; index < argc; ++index) {
      const std::string option = argv[index];
      if (option == "--help") {
        std::cout << "Usage: " << argv[0]
                  << " [--width ODD] [--height ODD] [--seed N] [--hours N]\n"
                     "Generate a terrain and run the simulation.\n";
        return 0;
      }
      if (index + 1 >= argc) {
        throw std::invalid_argument("Missing value for " + option);
      }

      const std::string value = argv[++index];
      if (option == "--seed") {
        seed = parseNumber(value, option,
                           std::numeric_limits<std::uint32_t>::max());
        seedProvided = true;
      } else if (option == "--width" || option == "--height" ||
                 option == "--hours") {
        const int number = static_cast<int>(
            parseNumber(value, option, std::numeric_limits<int>::max()));
        if (option == "--width") {
          parameters.width = number;
        } else if (option == "--height") {
          parameters.height = number;
        } else {
          hours = number;
        }
      } else {
        throw std::invalid_argument("Unknown option: " + option);
      }
    }

    if (!seedProvided) {
      const std::time_t now = std::time(nullptr);
      if (now == static_cast<std::time_t>(-1)) {
        throw std::runtime_error("Impossible de lire l'heure pour la graine");
      }
      seed = static_cast<std::uint32_t>(now);
    }

    std::srand(seed);
    Terrain terrain(parameters);
    terrain.generate();
    AntBehaviors behaviors{std::make_shared<StandardEatingBehavior>(),
                           std::make_shared<RememberingMovingBehavior>()};
    Simulation simulation(std::move(terrain), std::move(behaviors));

    std::cout << "Graine : " << seed << '\n';
    std::cout << "C colonie | $ nourriture | # obstacle | . libre | @ colonie occupée\n"
                 "R reine | E éclaireuse | O ouvrière | S soldat | X esclavagiste"
                 " | * types mélangés\n"
                 "Un symbole peut représenter plusieurs cases ou fourmis.\n";
    std::cout << "Début : 1 reine | nourriture : "
              << simulation.foodStock() << '\n';
    Display{}.render(simulation.terrain(), std::cout, 76, 32,
                     {{simulation.queen().position(), 'R'}});

    while (simulation.hours() < hours && !simulation.finished()) {
      simulation.playTurn();
      if (simulation.hours() % Constants::hoursPerDay == 0) {
        std::cout << "Jour " << simulation.hours() / Constants::hoursPerDay
                  << " | fourmis : "
                  << simulation.ants().size() + (simulation.queen().alive() ? 1 : 0)
                  << " | larves : " << simulation.larvae()
                  << " | nourriture : " << std::fixed << std::setprecision(3)
                  << simulation.foodStock() << '\n';
      }
    }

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
    return 0;
  } catch (const std::exception &error) {
    std::cerr << "Erreur : " << error.what() << '\n';
    return 1;
  }
}