#pragma once

#include <string>

#include "components/Component.h"

namespace circuitsim {

class HalfAdder final : public Component {
 public:
  HalfAdder(Simulator& simulator, std::string name);
  void evaluate() override;
};

}  // namespace circuitsim
