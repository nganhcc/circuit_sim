#include "wires/Pin.h"

#include "components/Component.h"
#include "wires/Wire.h"

namespace circuitsim {

Pin::Pin(Component& owner, std::string name, PinDirection direction)
    : owner_(&owner), name_(std::move(name)), direction_(direction) {}

const std::string& Pin::name() const {
  return name_;
}

PinDirection Pin::direction() const {
  return direction_;
}

Signal Pin::value() const {
  return value_;
}

void Pin::connect(Wire& wire) {
  wire_ = &wire;
  if (direction_ == PinDirection::Output) {
    wire.attachOutputPin(*this);
  } else {
    wire.attachInputPin(*this);
  }
}

void Pin::receive(Signal signal) {
  value_ = signal;
  if (direction_ == PinDirection::Input && owner_ != nullptr) {
    owner_->onInputChanged(*this);
  }
}

void Pin::drive(Signal signal, std::uint64_t delay) {
  if (direction_ != PinDirection::Output || wire_ == nullptr) {
    return;
  }

  value_ = signal;
  wire_->requestDrive(signal, delay);
}

}  // namespace circuitsim
