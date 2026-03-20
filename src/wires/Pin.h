#pragma once

#include <cstdint>
#include <string>

#include "core/Signal.h"

namespace circuitsim {

class Component;
class Wire;

enum class PinDirection {
  Input,
  Output,
};

class Pin {
 public:
  Pin(Component& owner, std::string name, PinDirection direction);

  const std::string& name() const;
  PinDirection direction() const;
  Signal value() const;

  void connect(Wire& wire);

  void receive(Signal signal);
  void drive(Signal signal, std::uint64_t delay = 1);

 private:
  Component* owner_;
  std::string name_;
  PinDirection direction_;
  Wire* wire_ = nullptr;
  Signal value_ = Signal::UNKNOWN;
};

}  // namespace circuitsim
