#pragma once

#include <cstdint>

extern "C" {
#include "tx_api.h"
}

namespace middleware {

using Tick = ULONG;

constexpr Tick kWaitForever = TX_WAIT_FOREVER;
constexpr uint32_t kTicksPerSecond = 500U;

constexpr Tick millisecondsToTicks(uint32_t milliseconds) {
  if (milliseconds == 0U) {
    return TX_NO_WAIT;
  }

  return static_cast<Tick>(
      (static_cast<uint64_t>(milliseconds) * kTicksPerSecond + 999U) / 1000U);
}

inline Tick tickCount() { return tx_time_get(); }

inline void delay_ms(uint32_t milliseconds) {
  (void)tx_thread_sleep(millisecondsToTicks(milliseconds));
}

inline void delayUntil(Tick &lastWake, uint32_t periodMs) {
  const Tick period = millisecondsToTicks(periodMs);
  const Tick nextWake = lastWake + period;
  const Tick now = tickCount();
  const auto remaining = static_cast<LONG>(nextWake - now);

  if (remaining > 0) {
    (void)tx_thread_sleep(static_cast<ULONG>(remaining));
    lastWake = nextWake;
  } else {
    lastWake = now;
    tx_thread_relinquish();
  }
}

class CriticalSection {
public:
  CriticalSection() : previousPosture_(tx_interrupt_control(TX_INT_DISABLE)) {}

  ~CriticalSection() { (void)tx_interrupt_control(previousPosture_); }

  CriticalSection(const CriticalSection &) = delete;
  CriticalSection &operator=(const CriticalSection &) = delete;

private:
  UINT previousPosture_;
};

[[noreturn]] inline void halt() {
  (void)tx_interrupt_control(TX_INT_DISABLE);
  for (;;) {
  }
}

} // namespace middleware
