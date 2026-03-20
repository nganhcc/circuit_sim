set(CIRCUITSIM_SOURCES
  core/Simulator.cpp
  wires/Pin.cpp
  wires/Wire.cpp
  components/Component.cpp
  components/gates/AndGate.cpp
  components/gates/OrGate.cpp
  components/gates/NotGate.cpp
  components/gates/XorGate.cpp
  components/composite/HalfAdder.cpp
)

add_library(circuitsim STATIC ${CIRCUITSIM_SOURCES})

target_include_directories(circuitsim
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_options(circuitsim
  PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
