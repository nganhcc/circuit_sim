#include <gtest/gtest.h>

#include "components/gates/AndGate.h"
#include "core/Signal.h"
#include "core/Simulator.h"
#include "wires/Wire.h"

TEST(GateTests, AndGateDrivesExpectedOutput) {
  circuitsim::Simulator simulator;
  auto* andGate = simulator.addComponent<circuitsim::AndGate>("and0");

  circuitsim::Wire* inA = simulator.addWire("inA");
  circuitsim::Wire* inB = simulator.addWire("inB");
  circuitsim::Wire* outY = simulator.addWire("outY");

  andGate->input("a").connect(*inA);
  andGate->input("b").connect(*inB);
  andGate->output("y").connect(*outY);

  inA->requestDrive(circuitsim::Signal::HIGH, 0);
  inB->requestDrive(circuitsim::Signal::HIGH, 0);

  simulator.run();

  EXPECT_EQ(outY->signal(), circuitsim::Signal::HIGH);
}
