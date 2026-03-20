#pragma once

#include <string>

#include "components/Component.h"

namespace circuitsim {

class NotGate final : public Component {
 public:
  NotGate(Simulator& simulator, std::string name);
  void evaluate() override;
};

}  // namespace circuitsim
