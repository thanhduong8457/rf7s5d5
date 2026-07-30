#include "app/ui_manager.hpp"

#include "middleware/rtos.hpp"

namespace app {

UIManager::UIManager(hal::IDigitalOutput &led) : led_(led) {}

void UIManager::initialize() {
  queue_.create("UI queue");
  led_.initialize();
  led_.set(false);
}

bool UIManager::sendEvent(BlinkEvent event, uint32_t timeoutMs) {
  return queue_.send(event, timeoutMs);
}

void UIManager::run() {
  bool serviceMode = false;
  BlinkEvent event{};

  for (;;) {
    if (serviceMode) {
      if (queue_.receive(event, middleware::kWaitForever)) {
        handleEvent(event, serviceMode);
      }
    } else if (queue_.receive(event, middleware::millisecondsToTicks(
                                         config::kBlinkPeriodMs))) {
      handleEvent(event, serviceMode);
    } else {
      led_.toggle();
    }
  }
}

void UIManager::handleEvent(BlinkEvent event, bool &serviceMode) {
  switch (event) {
  case BlinkEvent::ServiceMode:
    serviceMode = true;
    led_.set(false);
    break;
  case BlinkEvent::NormalMode:
    serviceMode = false;
    led_.set(false);
    break;
  case BlinkEvent::SettingSucceeded:
    if (serviceMode) {
      blinkStatus(config::kServiceLedSuccessBlinks);
    }
    break;
  case BlinkEvent::SettingFailed:
    if (serviceMode) {
      blinkStatus(config::kServiceLedFailureBlinks);
    }
    break;
  }
}

void UIManager::blinkStatus(uint8_t count) {
  for (uint8_t index = 0; index < count; ++index) {
    led_.set(true);
    middleware::delay_ms(config::kServiceLedPulseMs);
    led_.set(false);
    middleware::delay_ms(config::kServiceLedPulseMs);
  }
}

} // namespace app
