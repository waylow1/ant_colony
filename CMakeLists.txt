cmake_minimum_required(VERSION 3.16)
project(ants_colony VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(ants_colony
    src/app/main.cpp
    src/domain/ant.cpp
    src/domain/queen.cpp
    src/domain/scout.cpp
    src/domain/slave_master.cpp
    src/domain/soldier.cpp
    src/domain/worker.cpp
    src/domain/behaviors/eating_behavior.cpp
    src/domain/behaviors/moving_behavior.cpp
    src/inventory/stock.cpp
    src/simulation/board.cpp
)

target_include_directories(ants_colony PRIVATE include)