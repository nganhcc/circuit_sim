#include "components/Component.h"

#include <stdexcept>

#include "wires/Pin.h"

namespace circuitsim {

Component::Component(Simulator& simulator, std::string name)
    : simulator_(simulator), name_(std::move(name)) {}

const std::string& Component::name() const {
  return name_;
}

void Component::onInputChanged(Pin&) {
  evaluate();
}

Pin& Component::addInputPin(const std::string& pinName) {
  auto pin = std::make_unique<Pin>(*this, pinName, PinDirection::Input);
  Pin& ref = *pin;
  inputPins_.insert_or_assign(pinName, std::move(pin));
  return ref;
}

Pin& Component::addOutputPin(const std::string& pinName) {
  auto pin = std::make_unique<Pin>(*this, pinName, PinDirection::Output);
  Pin& ref = *pin;
  outputPins_.insert_or_assign(pinName, std::move(pin));
  return ref;
}

Pin& Component::input(const std::string& pinName) {
  auto it = inputPins_.find(pinName);
  if (it == inputPins_.end()) {
    throw std::runtime_error("missing input pin: " + pinName);
  }
  return *it->second;
}

Pin& Component::output(const std::string& pinName) {
  auto it = outputPins_.find(pinName);
  if (it == outputPins_.end()) {
    throw std::runtime_error("missing output pin: " + pinName);
  }
  return *it->second;
}

void Component::scheduleOutput(const std::string& pinName, Signal signal, std::uint64_t delay) {
  output(pinName).drive(signal, delay);
}

}  // namespace circuitsim
