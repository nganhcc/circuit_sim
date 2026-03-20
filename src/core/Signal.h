#pragma once

#include <string>

namespace circuitsim {

enum class Signal {
  LOW = 0,
  HIGH = 1,
  UNKNOWN = 2,
  HI_Z = 3,
};

inline bool isKnown(Signal signal) {
  return signal == Signal::LOW || signal == Signal::HIGH;
}

inline Signal andSignal(Signal left, Signal right) {
  if (left == Signal::LOW || right == Signal::LOW) {
    return Signal::LOW;
  }
  if (left == Signal::HIGH && right == Signal::HIGH) {
    return Signal::HIGH;
  }
  return Signal::UNKNOWN;
}

inline Signal orSignal(Signal left, Signal right) {
  if (left == Signal::HIGH || right == Signal::HIGH) {
    return Signal::HIGH;
  }
  if (left == Signal::LOW && right == Signal::LOW) {
    return Signal::LOW;
  }
  return Signal::UNKNOWN;
}

inline Signal notSignal(Signal value) {
  if (value == Signal::LOW) {
    return Signal::HIGH;
  }
  if (value == Signal::HIGH) {
    return Signal::LOW;
  }
  return Signal::UNKNOWN;
}

inline Signal xorSignal(Signal left, Signal right) {
  if (!isKnown(left) || !isKnown(right)) {
    return Signal::UNKNOWN;
  }
  return (left == right) ? Signal::LOW : Signal::HIGH;
}

inline std::string toString(Signal signal) {
  switch (signal) {
    case Signal::LOW:
      return "0";
    case Signal::HIGH:
      return "1";
    case Signal::UNKNOWN:
      return "X";
    case Signal::HI_Z:
      return "Z";
  }
  return "X";
}

}  // namespace circuitsim
