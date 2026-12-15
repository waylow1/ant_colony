cmake_minimum_required(VERSION 3.16)
project(ants_colony VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(ANTS_WITH_SFML "Build the graphical display with SFML 3" ON)

set(ANTS_DOMAIN_SOURCES
    src/domain/ant.cpp
    src/domain/ant_behaviors.cpp
    src/domain/queen.cpp
    src/domain/scout.cpp
    src/domain/slave_master.cpp
    src/domain/soldier.cpp
    src/domain/worker.cpp
)

set(ANTS_SIMULATION_SOURCES
    src/simulation/terrain.cpp
    src/simulation/display.cpp
    src/simulation/worker_search.cpp
)

set(ANTS_HANDLER_SOURCES
    src/handler/file_manager.cpp
)

add_executable(ants_colony
    src/app/main.cpp
    ${ANTS_DOMAIN_SOURCES}
    ${ANTS_SIMULATION_SOURCES}
    ${ANTS_HANDLER_SOURCES}
    src/simulation/simulation.cpp
)

target_include_directories(ants_colony PRIVATE include)

if(ANTS_WITH_SFML)
    find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)
    target_sources(ants_colony PRIVATE src/simulation/sfml_display.cpp)
    target_link_libraries(ants_colony PRIVATE SFML::Graphics SFML::Window SFML::System)
    target_compile_definitions(ants_colony PRIVATE ANTS_WITH_SFML)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(ants_domain_tests test/ants_test.cpp ${ANTS_DOMAIN_SOURCES})
    target_include_directories(ants_domain_tests PRIVATE include)
    add_test(NAME ants_domain_tests COMMAND ants_domain_tests)

    add_executable(terrain_tests test/terrain_test.cpp ${ANTS_SIMULATION_SOURCES})
    target_include_directories(terrain_tests PRIVATE include)
    add_test(NAME terrain_tests COMMAND terrain_tests)

    add_executable(simulation_tests test/simulation_test.cpp
        src/simulation/simulation.cpp ${ANTS_SIMULATION_SOURCES}
        ${ANTS_DOMAIN_SOURCES} ${ANTS_HANDLER_SOURCES})
    target_include_directories(simulation_tests PRIVATE include)
    add_test(NAME simulation_tests COMMAND simulation_tests)

    if(NOT ANTS_WITH_SFML)
        add_test(NAME first_run COMMAND ants_colony)
        set_tests_properties(first_run PROPERTIES
            PASS_REGULAR_EXPRESSION "Jour 1 \\| fourmis : 1 \\| larves : 2")
    endif()
endif()