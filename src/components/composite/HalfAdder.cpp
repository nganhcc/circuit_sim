#include "components/composite/HalfAdder.h"

#include "core/Signal.h"

namespace circuitsim {

HalfAdder::HalfAdder(Simulator& simulator, std::string name)
    : Component(simulator, std::move(name)) {
  addInputPin("a");
  addInputPin("b");
  addOutputPin("sum");
  addOutputPin("carry");
}

void HalfAdder::evaluate() {
  Signal a = input("a").value();
  Signal b = input("b").value();

  scheduleOutput("sum", xorSignal(a, b));
  scheduleOutput("carry", andSignal(a, b));
}

}  // namespace circuitsim
