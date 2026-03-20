include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(circuitsim_tests
  unit/SignalTests.cpp
  unit/SimulatorTests.cpp
  unit/GateTests.cpp
  integration/HalfAdderIntegrationTests.cpp
  integration/RaceConditionsTests.cpp
)

target_link_libraries(circuitsim_tests
  PRIVATE
    circuitsim
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(circuitsim_tests)
