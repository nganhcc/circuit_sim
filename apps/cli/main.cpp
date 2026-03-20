#include <iostream>

#include "components/composite/HalfAdder.h"
#include "core/Signal.h"
#include "core/Simulator.h"
#include "wires/Wire.h"

int main() {
  circuitsim::Simulator simulator;

  auto* halfAdder = simulator.addComponent<circuitsim::HalfAdder>("ha0");

  circuitsim::Wire* a = simulator.addWire("a");
  circuitsim::Wire* b = simulator.addWire("b");
  circuitsim::Wire* sum = simulator.addWire("sum");
  circuitsim::Wire* carry = simulator.addWire("carry");

  halfAdder->input("a").connect(*a);
  halfAdder->input("b").connect(*b);
  halfAdder->output("sum").connect(*sum);
  halfAdder->output("carry").connect(*carry);

  a->requestDrive(circuitsim::Signal::HIGH, 0);
  b->requestDrive(circuitsim::Signal::LOW, 0);

  simulator.run();

  std::cout << "sum=" << circuitsim::toString(sum->signal())
            << " carry=" << circuitsim::toString(carry->signal()) << "\n";

  return 0;
}
