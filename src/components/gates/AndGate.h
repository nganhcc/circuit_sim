#pragma once

#include <string>

#include "components/Component.h"

namespace circuitsim {

class AndGate final : public Component {
 public:
  AndGate(Simulator& simulator, std::string name);
  void evaluate() override;
};

}  // namespace circuitsim
