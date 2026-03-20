#include <gtest/gtest.h>

#include "core/Signal.h"

using circuitsim::Signal;

TEST(SignalTests, AndTruthTableKnownValues) {
  EXPECT_EQ(circuitsim::andSignal(Signal::LOW, Signal::LOW), Signal::LOW);
  EXPECT_EQ(circuitsim::andSignal(Signal::LOW, Signal::HIGH), Signal::LOW);
  EXPECT_EQ(circuitsim::andSignal(Signal::HIGH, Signal::HIGH), Signal::HIGH);
}

TEST(SignalTests, UnknownPropagation) {
  EXPECT_EQ(circuitsim::andSignal(Signal::UNKNOWN, Signal::HIGH), Signal::UNKNOWN);
  EXPECT_EQ(circuitsim::orSignal(Signal::UNKNOWN, Signal::LOW), Signal::UNKNOWN);
  EXPECT_EQ(circuitsim::xorSignal(Signal::UNKNOWN, Signal::HIGH), Signal::UNKNOWN);
}
