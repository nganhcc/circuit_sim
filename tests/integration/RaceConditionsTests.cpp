#include <gtest/gtest.h>

#include "components/gates/XorGate.h"
#include "core/Signal.h"
#include "core/Simulator.h"
#include "wires/Wire.h"

TEST(RaceConditionsTests, DeterministicForSameTimestampInputChanges) {
  for (int i = 0; i < 10; ++i) {
    circuitsim::Simulator simulator;
    auto* xorGate = simulator.addComponent<circuitsim::XorGate>("xor0");

    circuitsim::Wire* inA = simulator.addWire("inA");
    circuitsim::Wire* inB = simulator.addWire("inB");
    circuitsim::Wire* outY = simulator.addWire("outY");

    xorGate->input("a").connect(*inA);
    xorGate->input("b").connect(*inB);
    xorGate->output("y").connect(*outY);

    inA->requestDrive(circuitsim::Signal::HIGH, 0);
    inB->requestDrive(circuitsim::Signal::HIGH, 0);

    simulator.run();
    EXPECT_EQ(outY->signal(), circuitsim::Signal::LOW);
  }
}
