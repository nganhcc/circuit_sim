# Architecture Notes

## Layering
- core: simulator event queue and signal semantics.
- wires: pin/wire observer connections.
- components: abstract component interface and implementations.

## Ownership
- `Simulator` owns `Component` and `Wire` instances with `std::unique_ptr`.
- `Pin` and `Wire` store non-owning raw pointers for graph edges.

## Event Model
- Components evaluate when inputs change.
- Outputs are committed through scheduled events (two-phase update), not immediate mutation.
