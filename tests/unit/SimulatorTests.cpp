#include <gtest/gtest.h>

#include <vector>

#include "core/Simulator.h"

TEST(SimulatorTests, OrdersEventsByTimestampThenInsertionOrder) {
  circuitsim::Simulator simulator;
  std::vector<int> order;

  simulator.schedule(5, [&order]() { order.push_back(2); });
  simulator.schedule(3, [&order]() { order.push_back(1); });
  simulator.schedule(5, [&order]() { order.push_back(3); });

  simulator.run();

  ASSERT_EQ(order.size(), 3u);
  EXPECT_EQ(order[0], 1);
  EXPECT_EQ(order[1], 2);
  EXPECT_EQ(order[2], 3);
}
