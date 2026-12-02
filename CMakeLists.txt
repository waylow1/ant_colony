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

add_executable(ants_colony
    src/app/main.cpp
    ${ANTS_DOMAIN_SOURCES}
    src/inventory/stock.cpp
    src/simulation/board.cpp
)

target_include_directories(ants_colony PRIVATE include)

include(CTest)
if(BUILD_TESTING)
    add_executable(ants_domain_tests test/ants_test.cpp ${ANTS_DOMAIN_SOURCES})
    target_include_directories(ants_domain_tests PRIVATE include)
    add_test(NAME ants_domain_tests COMMAND ants_domain_tests)
endif()