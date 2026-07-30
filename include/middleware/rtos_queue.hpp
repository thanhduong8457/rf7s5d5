#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#include "middleware/rtos.hpp"

namespace middleware {

/**
 * Fixed-capacity, type-safe ThreadX queue.
 *
 * ThreadX native queues are limited to messages of 1-16 ULONG words. This
 * wrapper keeps arbitrary application messages in a statically allocated ring
 * and uses a ThreadX semaphore only for blocking/wakeup behavior.
 */
template <typename T, std::size_t Capacity> class RtosQueue {
  static_assert(Capacity > 0U);

public:
  void create(const char *name) {
    if (TX_SUCCESS !=
        tx_semaphore_create(&itemsAvailable_, const_cast<char *>(name), 0U)) {
      halt();
    }
    created_ = true;
  }

  bool send(const T &item, uint32_t timeoutMs = 0U) {
    if (!created_) {
      return false;
    }

    const Tick timeout = millisecondsToTicks(timeoutMs);
    const Tick deadline = tickCount() + timeout;

    do {
      if (tryPush(item)) {
        return true;
      }

      if (timeout == TX_NO_WAIT) {
        return false;
      }

      (void)tx_thread_sleep(1U);
    } while (static_cast<LONG>(deadline - tickCount()) > 0);

    return tryPush(item);
  }

  bool sendFromIsr(const T &item, void *higherPriorityTaskWoken = nullptr) {
    (void)higherPriorityTaskWoken;
    return created_ && tryPush(item);
  }

  bool receive(T &item, Tick ticksToWait) {
    if (!created_ ||
        TX_SUCCESS != tx_semaphore_get(&itemsAvailable_, ticksToWait)) {
      return false;
    }

    const UINT previousPosture = tx_interrupt_control(TX_INT_DISABLE);
    item = buffer_[head_];
    head_ = (head_ + 1U) % Capacity;
    --count_;
    (void)tx_interrupt_control(previousPosture);
    return true;
  }

private:
  bool tryPush(const T &item) {
    const UINT previousPosture = tx_interrupt_control(TX_INT_DISABLE);
    if (count_ == Capacity) {
      (void)tx_interrupt_control(previousPosture);
      return false;
    }

    buffer_[tail_] = item;
    tail_ = (tail_ + 1U) % Capacity;
    ++count_;
    (void)tx_interrupt_control(previousPosture);

    return TX_SUCCESS == tx_semaphore_put(&itemsAvailable_);
  }

  std::array<T, Capacity> buffer_{};
  TX_SEMAPHORE itemsAvailable_{};
  std::size_t head_ = 0U;
  std::size_t tail_ = 0U;
  volatile std::size_t count_ = 0U;
  bool created_ = false;
};

} // namespace middleware
