#include "ants/simulation/sfml_display.hpp"

#include "ants/domain/scout.hpp"
#include "ants/domain/slave_master.hpp"
#include "ants/domain/soldier.hpp"
#include "ants/domain/worker.hpp"

#include <SFML/Graphics.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <stdexcept>
#include <string>

namespace {
std::uint8_t mixChannel(std::uint8_t from, std::uint8_t to, float amount) {
  return static_cast<std::uint8_t>(from + (to - from) * amount);
}

sf::Color trailColor(sf::Color base, double pheromones) {
  const sf::Color trail(30, 30, 30);
  const float amount = static_cast<float>(std::sqrt(
      std::log1p(pheromones) / std::log1p(Constants::pheromoneMax)));
  return sf::Color(mixChannel(base.r, trail.r, amount),
                   mixChannel(base.g, trail.g, amount),
                   mixChannel(base.b, trail.b, amount));
}

sf::Color cellColor(const Cell &cell) {
  const bool explored = cell.explored();
  switch (cell.type()) {
  case CellType::COLONY:
    return sf::Color(165, 112, 62);
  case CellType::FOOD:
    return explored ? sf::Color(85, 180, 90) : sf::Color(55, 105, 65);
  case CellType::OBSTACLE:
    return explored ? sf::Color(90, 100, 105) : sf::Color(40, 45, 50);
  case CellType::EMPTY:
    return trailColor(explored ? sf::Color(205, 230, 180)
                               : sf::Color(165, 170, 170),
                      cell.pheromones());
  }
  throw std::logic_error("Unknown cell type");
}

sf::Color antColor(const Ant &ant) {
  if (dynamic_cast<const Scout *>(&ant)) {
    return sf::Color(30, 130, 230);
  }
  if (dynamic_cast<const Soldier *>(&ant)) {
    return sf::Color(210, 55, 55);
  }
  if (const auto *worker = dynamic_cast<const Worker *>(&ant)) {
    if (worker->carriedFood() != 0) {
      return sf::Color(250, 230, 30);
    }
    return sf::Color(255, 155, 35);
  }
  if (dynamic_cast<const SlaveMaster *>(&ant)) {
    return sf::Color(150, 50, 180);
  }
  throw std::logic_error("Unknown ant type");
}

void addCell(sf::VertexArray &vertices, Position position, sf::Color color) {
  const float x = static_cast<float>(position.x);
  const float y = static_cast<float>(position.y);
  vertices.append(sf::Vertex{{x, y}, color});
  vertices.append(sf::Vertex{{x + 1, y}, color});
  vertices.append(sf::Vertex{{x + 1, y + 1}, color});
  vertices.append(sf::Vertex{{x, y}, color});
  vertices.append(sf::Vertex{{x + 1, y + 1}, color});
  vertices.append(sf::Vertex{{x, y + 1}, color});
}
} // namespace

void SfmlDisplay::run(Simulation &simulation, int maxHours,
                      const std::function<void()> &afterTurn) const {
#if defined(__linux__)
  if (std::getenv("DISPLAY") == nullptr || *std::getenv("DISPLAY") == '\0') {
    throw std::runtime_error("SFML requires an X11 display (DISPLAY)");
  }
#endif
  const Terrain &terrain = simulation.terrain();
  const sf::Vector2u desktopSize = sf::VideoMode::getDesktopMode().size;
  const float maxWidth = desktopSize.x * 0.9f;
  const float maxHeight = desktopSize.y * 0.9f;
  const float scale =
      std::min(maxWidth / terrain.width(), maxHeight / terrain.height());
  const unsigned int width =
      std::max(1u, static_cast<unsigned int>(terrain.width() * scale));
  const unsigned int height =
      std::max(1u, static_cast<unsigned int>(terrain.height() * scale));
  sf::RenderWindow window(sf::VideoMode({width, height}), "Colonie de fourmis",
                          sf::Style::Titlebar | sf::Style::Close);
  window.setFramerateLimit(60);
  window.setView(sf::View(sf::FloatRect({0.f, 0.f},
                                       {static_cast<float>(terrain.width()),
                                        static_cast<float>(terrain.height())})));
  sf::Clock clock;
  float elapsed = 0.f;
  bool paused = false;
  bool redraw = true;
  sf::VertexArray cells(sf::PrimitiveType::Triangles);
  sf::VertexArray ants(sf::PrimitiveType::Triangles);

  while (window.isOpen()) {
    while (const auto event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
      } else if (const auto *key = event->getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Space) {
          paused = !paused;
        }
      }
    }
    if (!window.isOpen()) {
      break;
    }

    const float frameTime = std::min(clock.restart().asSeconds(), 0.25f);
    elapsed = paused ? 0.f : elapsed + frameTime;
    while (!paused && simulation.hours() < maxHours && !simulation.finished() &&
           elapsed >= Constants::simulationHourSeconds) {
      simulation.playTurn();
      afterTurn();
      elapsed -= Constants::simulationHourSeconds;
      redraw = true;
    }

    if (redraw) {
      cells.clear();
      for (int y = 0; y < terrain.height(); ++y) {
        for (int x = 0; x < terrain.width(); ++x) {
          addCell(cells, {x, y}, cellColor(terrain.cell({x, y})));
        }
      }
      ants.clear();
      for (const auto &ant : simulation.ants()) {
        addCell(ants, ant->position(), antColor(*ant));
      }
      if (simulation.queen().alive()) {
        addCell(ants, simulation.queen().position(), sf::Color::Magenta);
      }
      redraw = false;
    }
    const bool finished = simulation.finished() || simulation.hours() >= maxHours;
    window.setTitle("Colonie | h: " + std::to_string(simulation.hours()) +
                    " | fourmis: " + std::to_string(simulation.ants().size() +
                                                     (simulation.queen().alive() ? 1 : 0)) +
                    " | nourriture: " + std::to_string(simulation.foodStock()) +
                    (finished ? " | termine" : paused ? " | pause" : ""));
    window.clear();
    window.draw(cells);
    window.draw(ants);
    window.display();
  }
}
