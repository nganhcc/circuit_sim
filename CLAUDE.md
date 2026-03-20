# Project: Digital Circuit Simulator (C++)

An event-driven, gate-level digital circuit simulator designed to bridge the gap between architectural theory (MIT 6.004) and software implementation.

## Tech Stack
- **Language:** C++ (utilizing concepts and modern memory management)
- **Build System:** CMake
- **Compiler Target:** Clang/LLVM (optimized for Apple Silicon/M-series)
- **Testing:** GoogleTest (suggested for logic verification)

## Architecture Principles
- **Event-Driven Simulation:** We do not poll gates every tick. We use a `std::priority_queue` to schedule events based on timestamped signal changes.
- **4-State Logic:** All signals must support `LOW`, `HIGH`, `UNKNOWN` (X), and `HI_Z` (High Impedance).
- **Observer Pattern:** Wires act as observers. When a gate output changes, the wire notifies all connected input pins to schedule a re-evaluation.
- **Composite Pattern:** Components can be primitive (AND, OR) or composite (Adders, Registers) to allow for hierarchical design.
- **Two-Phase Update:** To prevent race conditions, gates calculate their `nextState` during evaluation and only "commit" the value when the scheduler triggers the event.

## Core Core Entities
- `Simulator`: The central engine managing the global simulation time and event queue.
- `Component`: Abstract base class for all logic units.
- `Wire`: The edge in our directed graph; carries `Signal` states between pins.
- `Pin`: The interface point between a `Component` and a `Wire`.

## Coding Standards
- **Naming:** `PascalCase` for Classes, `camelCase` for methods/variables, `kPascalCase` for constants.
- **Memory:** Prefer `std::unique_ptr` for component ownership and raw pointers for non-owning graph connections (Wires/Pins).
- **Headers:** Use `#pragma once`. Keep headers lean; use forward declarations where possible.
- **Error Handling:** Use `std::optional` or custom Result types for logic errors; avoid exceptions in the hot-path of the simulation.

## Build & Test Commands
- **Configure:** `cmake -B build`
- **Build:** `cmake --build build -j`
- **Run Tests:** `ctest --test-dir build`
- **Clean:** `rm -rf build`

## Project Status & Rules
- This is a low-level project. Avoid adding high-level GUI libraries until the core engine is verified via CLI/Unit tests.
- When suggesting new components, ensure they inherit from `Component` and implement the `evaluate()` method.