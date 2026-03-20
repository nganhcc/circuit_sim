#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "core/Signal.h"

namespace circuitsim {

class Simulator;
class Pin;

class Wire {
 public:
  Wire(Simulator& simulator, std::string name);

  const std::string& name() const;
  Signal signal() const;

  void attachOutputPin(Pin& pin);
  void attachInputPin(Pin& pin);

  void requestDrive(Signal newSignal, std::uint64_t delay = 1);

 private:
  void commitSignal(Signal newSignal);

  Simulator* simulator_;
  std::string name_;
  Signal signal_ = Signal::UNKNOWN;
  Pin* driver_ = nullptr;
  std::vector<Pin*> sinks_;
};

}  // namespace circuitsim
