#include "ants/simulation/display.hpp"
#include "ants/simulation/terrain.hpp"

#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>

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
} 

int main(int argc, char *argv[]) {
  try {
    TerrainParameters parameters;
    std::uint32_t seed = 0;
    bool seedProvided = false;

    for (int index = 1; index < argc; ++index) {
      const std::string option = argv[index];
      if (option == "--help") {
        std::cout << "Usage: " << argv[0]
                  << " [--width ODD] [--height ODD] [--seed N]\n"
                     "Generate a terrain and display it in the terminal.\n";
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
      } else if (option == "--width" || option == "--height") {
        const int dimension = static_cast<int>(
            parseNumber(value, option, std::numeric_limits<int>::max()));
        if (option == "--width") {
          parameters.width = dimension;
        } else {
          parameters.height = dimension;
        }
      } else {
        throw std::invalid_argument("Unknown option: " + option);
      }
    }

    if (!seedProvided) {
      std::random_device seedSource;
      seed = seedSource();
    }

    Terrain terrain(parameters);
    std::mt19937 random(seed);
    terrain.generate(random);

    std::cout << "Graine : " << seed << '\n';
    Display{}.render(terrain, std::cout);
    return 0;
  } catch (const std::exception &error) {
    std::cerr << "Erreur : " << error.what() << '\n';
    return 1;
  }
}