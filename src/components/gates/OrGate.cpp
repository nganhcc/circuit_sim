#include "components/gates/OrGate.h"

#include "core/Signal.h"

namespace circuitsim {

OrGate::OrGate(Simulator& simulator, std::string name)
    : Component(simulator, std::move(name)) {
  addInputPin("a");
  addInputPin("b");
  addOutputPin("y");
}

void OrGate::evaluate() {
  scheduleOutput("y", orSignal(input("a").value(), input("b").value()));
}

}  // namespace circuitsim
