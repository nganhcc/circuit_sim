#include "components/gates/AndGate.h"

#include "core/Signal.h"

namespace circuitsim {

AndGate::AndGate(Simulator& simulator, std::string name)
    : Component(simulator, std::move(name)) {
  addInputPin("a");
  addInputPin("b");
  addOutputPin("y");
}

void AndGate::evaluate() {
  scheduleOutput("y", andSignal(input("a").value(), input("b").value()));
}

}  // namespace circuitsim
