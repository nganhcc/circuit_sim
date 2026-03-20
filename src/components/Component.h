#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>

#include "core/Signal.h"

namespace circuitsim {

class Simulator;
class Pin;

class Component {
 public:
  Component(Simulator& simulator, std::string name);
  virtual ~Component() = default;

  const std::string& name() const;

  virtual void evaluate() = 0;
  virtual void onInputChanged(Pin& changedPin);

  Pin& addInputPin(const std::string& pinName);
  Pin& addOutputPin(const std::string& pinName);

  Pin& input(const std::string& pinName);
  Pin& output(const std::string& pinName);

 protected:
  void scheduleOutput(const std::string& pinName, Signal signal, std::uint64_t delay = 1);

  Simulator& simulator_;

 private:
  std::string name_;
  std::unordered_map<std::string, std::unique_ptr<Pin>> inputPins_;
  std::unordered_map<std::string, std::unique_ptr<Pin>> outputPins_;
};

}  // namespace circuitsim
