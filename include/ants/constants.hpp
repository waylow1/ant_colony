#pragma once

#include <array>

namespace Constants {
constexpr int terrainWidth = 211;
constexpr int terrainHeight = 201;
constexpr int hoursPerDay = 24;
constexpr int antLifeDays = 365;
constexpr int queenLifeDays = 10 * antLifeDays;
constexpr float simulationHourSeconds = 0.005f;
constexpr int workerMaturityDays = 15;
constexpr int scoutMaturityDays = 2;
constexpr int slaveDaysWithoutFood = 10;

constexpr double initialFoodStock = 200.0;
constexpr double queenDailyFood = 0.01;
constexpr double antDailyFood = 0.001;
constexpr int larvaePerDay = 2;
constexpr int maxStolenLarvae = 2;
constexpr double workerPheromoneReserve = 500.0;

constexpr double pheromoneMax = 1000.0;
constexpr double pheromoneEvaporationRate = 0.10;
constexpr double pheromoneDiffusionRate = 0.002;
constexpr double pheromoneDropRatio = 0.05;
constexpr double pheromoneMinimum = 0.01;
constexpr int followPheromonePercent = 90;

constexpr int cellCapacity = 12;
constexpr int colonyCellCapacity = 100;
constexpr int antsPerColonyCell = 100;
constexpr int percent = 100;
constexpr int workerBirthPercent = 80;
constexpr int soldierBirthPercent = 15;

constexpr double obstacleCoverage = 0.30;
constexpr std::array<int, 6> obstacleSizeThresholds = {50, 80, 90, 95, 99, 100};
constexpr double smallFoodCoverage = 0.0002;
constexpr int smallFoodStock = 10;
constexpr int largeFoodStock = 100000;
constexpr int largeFoodCells = 5;
constexpr int largeFoodPerCell = largeFoodStock / largeFoodCells;
} // namespace Constants
