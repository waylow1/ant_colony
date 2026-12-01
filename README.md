# Ants Colony

## Structure

- `include/ants/` contains the public headers, grouped by domain, behaviors,
  inventory, and simulation.
- `src/app/` contains the application entry point.
- `src/domain/`, `src/inventory/`, and `src/simulation/` contain the matching
  implementations.

## Build

```sh
cmake -S . -B build
cmake --build build
```