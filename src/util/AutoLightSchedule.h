#pragma once

#include <cstdint>

namespace auto_light {

constexpr uint16_t MINUTES_PER_DAY = 24 * 60;

constexpr bool isInWindow(const uint16_t currentMinute, const uint16_t startMinute, const uint16_t endMinute) {
  if (currentMinute >= MINUTES_PER_DAY || startMinute >= MINUTES_PER_DAY || endMinute >= MINUTES_PER_DAY ||
      startMinute == endMinute) {
    return false;
  }
  if (startMinute < endMinute) return currentMinute >= startMinute && currentMinute < endMinute;
  return currentMinute >= startMinute || currentMinute < endMinute;
}

}  // namespace auto_light
