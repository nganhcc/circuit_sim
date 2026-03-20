#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <queue>
#include <string>
#include <vector>

namespace circuitsim {

class Component;
class Wire;

class Simulator {
 public:
  using Timestamp = std::uint64_t;

  Simulator() = default;

  Timestamp now() const;

  void schedule(Timestamp at, std::function<void()> action);
  void scheduleAfter(Timestamp delay, std::function<void()> action);

  bool step();
  void run();

  template <typename T, typename... Args>
  T* addComponent(Args&&... args) {
    auto component = std::make_unique<T>(*this, std::forward<Args>(args)...);
    T* raw = component.get();
    components_.push_back(std::move(component));
    return raw;
  }

  Wire* addWire(std::string name);

 private:
  struct Event {
    Timestamp time;
    std::uint64_t sequence;
    std::function<void()> action;
  };

  struct EventCompare {
    bool operator()(const Event& left, const Event& right) const {
      if (left.time != right.time) {
        return left.time > right.time;
      }
      return left.sequence > right.sequence;
    }
  };

  Timestamp now_ = 0;
  std::uint64_t nextSequence_ = 0;
  std::priority_queue<Event, std::vector<Event>, EventCompare> events_;
  std::vector<std::unique_ptr<Component>> components_;
  std::vector<std::unique_ptr<Wire>> wires_;
};

}  // namespace circuitsim
