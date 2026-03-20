#pragma once

#include <string>

#include "components/Component.h"

namespace circuitsim {

class XorGate final : public Component {
 public:
  XorGate(Simulator& simulator, std::string name);
  void evaluate() override;
};

}  // namespace circuitsim
