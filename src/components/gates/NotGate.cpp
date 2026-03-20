#include "components/gates/NotGate.h"

#include "core/Signal.h"

namespace circuitsim {

NotGate::NotGate(Simulator& simulator, std::string name)
    : Component(simulator, std::move(name)) {
  addInputPin("a");
  addOutputPin("y");
}

void NotGate::evaluate() {
  scheduleOutput("y", notSignal(input("a").value()));
}

}  // namespace circuitsim
