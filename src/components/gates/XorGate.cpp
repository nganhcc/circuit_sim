#include "components/gates/XorGate.h"

#include "core/Signal.h"

namespace circuitsim {

XorGate::XorGate(Simulator& simulator, std::string name)
    : Component(simulator, std::move(name)) {
  addInputPin("a");
  addInputPin("b");
  addOutputPin("y");
}

void XorGate::evaluate() {
  scheduleOutput("y", xorSignal(input("a").value(), input("b").value()));
}

}  // namespace circuitsim
