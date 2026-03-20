#include "wires/Wire.h"

#include <algorithm>

#include "core/Simulator.h"
#include "wires/Pin.h"

namespace circuitsim {

Wire::Wire(Simulator& simulator, std::string name)
    : simulator_(&simulator), name_(std::move(name)) {}

const std::string& Wire::name() const {
  return name_;
}

Signal Wire::signal() const {
  return signal_;
}

void Wire::attachOutputPin(Pin& pin) {
  if (driver_ == nullptr || driver_ == &pin) {
    driver_ = &pin;
  }
}

void Wire::attachInputPin(Pin& pin) {
  auto it = std::find(sinks_.begin(), sinks_.end(), &pin);
  if (it == sinks_.end()) {
    sinks_.push_back(&pin);
  }
}

void Wire::requestDrive(Signal newSignal, std::uint64_t delay) {
  simulator_->scheduleAfter(delay, [this, newSignal]() { commitSignal(newSignal); });
}

void Wire::commitSignal(Signal newSignal) {
  if (newSignal == signal_) {
    return;
  }

  signal_ = newSignal;
  for (Pin* sink : sinks_) {
    sink->receive(signal_);
  }
}

}  // namespace circuitsim
