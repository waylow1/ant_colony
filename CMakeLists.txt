cmake_minimum_required(VERSION 3.16)
project(ants_colony VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(ANTS_DOMAIN_SOURCES
    src/domain/ant.cpp
    src/domain/queen.cpp
    src/domain/scout.cpp
    src/domain/slave_master.cpp
    src/domain/soldier.cpp
    src/domain/worker.cpp
)

set(ANTS_SIMULATION_SOURCES
    src/simulation/terrain.cpp
    src/simulation/display.cpp
)

add_executable(ants_colony
    src/app/main.cpp
    ${ANTS_DOMAIN_SOURCES}
    ${ANTS_SIMULATION_SOURCES}
    src/inventory/stock.cpp
)

target_include_directories(ants_colony PRIVATE include)

include(CTest)
if(BUILD_TESTING)
    add_executable(ants_domain_tests test/ants_test.cpp ${ANTS_DOMAIN_SOURCES})
    target_include_directories(ants_domain_tests PRIVATE include)
    add_test(NAME ants_domain_tests COMMAND ants_domain_tests)

    add_executable(terrain_tests test/terrain_test.cpp ${ANTS_SIMULATION_SOURCES})
    target_include_directories(terrain_tests PRIVATE include)
    add_test(NAME terrain_tests COMMAND terrain_tests)
endif()