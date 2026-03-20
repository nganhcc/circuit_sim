## Plan: Balanced C++ Simulator Scaffold

Establish a balanced initial project scaffold for an event-driven digital circuit simulator: core engine, primitive gates, one composite component, CLI entrypoint, and tests. Keep headers colocated with source (no separate include tree yet) and use one primary CMake library target to reduce early build complexity while preserving clean layering.

**Steps**
1. Define the top-level scaffold and ownership boundaries (*blocks all later steps*): create `src`, `apps/cli`, `tests/unit`, `tests/integration`, and `docs` layout; keep module boundaries aligned with event-driven architecture (core, wires, components, gates, composite).
2. Build system baseline (*depends on 1*): set root CMake to include `src`, `apps`, and `tests`; implement a single library target (e.g., `circuitsim`) sourced from module folders; wire one CLI executable linked against the library.
3. Core simulation contracts (*depends on 1 and 2*): define `Signal` 4-state logic type, `Pin`, `Wire`, `Component`, and `Simulator` interfaces with two-phase update semantics (evaluate now, commit on scheduled event).
4. Primitive logic layer (*depends on 3*): add AND/OR/NOT/XOR gate implementations and shared truth-table behavior; ensure all gate output transitions are scheduled through `Simulator` rather than immediate propagation.
5. Composite starter component (*depends on 4; parallel with step 6 setup prep*): implement one composite (recommended: half-adder) using primitive gates to validate composite pattern and composition wiring.
6. Test harness and first test suite (*depends on 2; test cases depend on 3/4/5*): configure GoogleTest; add unit tests for signal semantics, event ordering, wire notification, primitive gate truth tables; add one integration test for a multi-gate path and one race-condition/two-phase update test.
7. CLI runner skeleton (*depends on 2 and 3; parallel with most of step 6*): add minimal command flow to instantiate a small circuit, set input values, run simulation, and print outputs for manual sanity checks.
8. Documentation pass (*depends on 3–7*): capture architecture notes for layering rules, ownership model (`unique_ptr` ownership in simulator, raw non-owning links for graph edges), and event queue semantics.

**Relevant files**
- `/Users/nganh.cc/Desktop/circuit_sim/CLAUDE.md` — architecture constraints and coding standards source-of-truth to preserve while scaffolding.

**Verification**
1. Configure/build succeeds on macOS Clang: run configure and build commands from project root with no target link cycles.
2. Test discovery works: GoogleTest binaries register and execute unit + integration suites.
3. Determinism check: repeated runs of race-condition/two-phase tests produce identical outputs.
4. Manual smoke check: CLI can run a small known circuit and prints expected 4-state outputs.
5. Layering check: module dependencies remain acyclic (no composite-to-core back edges other than defined interfaces).

**Decisions**
- Included scope: balanced scaffold (core + primitives + one composite + CLI + tests).
- Excluded for now: GUI, advanced component registry/factory expansion, public `include/` API split.
- CMake choice: single library target first, with option to split into per-module targets after stabilization.
- Header strategy: colocated headers/sources initially for faster iteration.

**Further Considerations**
1. Composite choice recommendation: Half-adder first (smallest useful proof of composite pattern) vs Register first (introduces state/clock complexity early).
2. Optional near-term enhancement: add lightweight text-based circuit fixture format only after core tests are stable.
3. Refactor trigger: split to per-module CMake targets when compile time or ownership boundaries become hard to reason about.