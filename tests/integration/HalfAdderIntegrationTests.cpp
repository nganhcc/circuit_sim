#include <gtest/gtest.h>

#include "components/composite/HalfAdder.h"
#include "core/Signal.h"
#include "core/Simulator.h"
#include "wires/Wire.h"

TEST(HalfAdderIntegrationTests, ComputesSumAndCarry) {
  circuitsim::Simulator simulator;
  auto* halfAdder = simulator.addComponent<circuitsim::HalfAdder>("ha0");

  circuitsim::Wire* inA = simulator.addWire("inA");
  circuitsim::Wire* inB = simulator.addWire("inB");
  circuitsim::Wire* sum = simulator.addWire("sum");
  circuitsim::Wire* carry = simulator.addWire("carry");

  halfAdder->input("a").connect(*inA);
  halfAdder->input("b").connect(*inB);
  halfAdder->output("sum").connect(*sum);
  halfAdder->output("carry").connect(*carry);

  inA->requestDrive(circuitsim::Signal::HIGH, 0);
  inB->requestDrive(circuitsim::Signal::HIGH, 0);

  simulator.run();

  EXPECT_EQ(sum->signal(), circuitsim::Signal::LOW);
  EXPECT_EQ(carry->signal(), circuitsim::Signal::HIGH);
}
