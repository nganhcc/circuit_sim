#pragma once

#include <string>

#include "components/Component.h"

namespace circuitsim {

class OrGate final : public Component {
 public:
  OrGate(Simulator& simulator, std::string name);
  void evaluate() override;
};

}  // namespace circuitsim
