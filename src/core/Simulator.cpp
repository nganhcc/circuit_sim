#include "core/Simulator.h"

#include <utility>

#include "wires/Wire.h"

namespace circuitsim {

Simulator::Timestamp Simulator::now() const {
  return now_;
}

void Simulator::schedule(Timestamp at, std::function<void()> action) {
  events_.push(Event{at, nextSequence_++, std::move(action)});
}

void Simulator::scheduleAfter(Timestamp delay, std::function<void()> action) {
  schedule(now_ + delay, std::move(action));
}

bool Simulator::step() {
  if (events_.empty()) {
    return false;
  }

  Event event = std::move(const_cast<Event&>(events_.top()));
  events_.pop();
  now_ = event.time;
  event.action();
  return true;
}

void Simulator::run() {
  while (step()) {
  }
}

Wire* Simulator::addWire(std::string name) {
  auto wire = std::make_unique<Wire>(*this, std::move(name));
  Wire* raw = wire.get();
  wires_.push_back(std::move(wire));
  return raw;
}

}  // namespace circuitsim
