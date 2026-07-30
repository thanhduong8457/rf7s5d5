#pragma once

#include <cstdint>

#include "hal/digital_output.hpp"
#include "hal/encoder.hpp"
#include "hal/pwm_output.hpp"
#include "hal/uart.hpp"

extern "C" {
#include "hal_data.h"
#include "tx_api.h"
}

namespace platform::s5d5 {

class SynergyUart final : public hal::IUart {
public:
  explicit SynergyUart(const uart_instance_t &instance);

  void initialize() override;
  void setRxSink(hal::IUartRxSink *sink) override;
  void send(char ch) override;
  void send(const char *text) override;
  void handleCallback(const uart_callback_args_t &args);

private:
  const uart_instance_t &instance_;
  hal::IUartRxSink *sink_ = nullptr;
  TX_SEMAPHORE transmitComplete_{};
  uint8_t transmitByte_ = 0U;
  bool initialized_ = false;
};

class SynergyDigitalOutput final : public hal::IDigitalOutput {
public:
  SynergyDigitalOutput(ioport_port_pin_t pin, bool activeLow);

  void initialize() override;
  void set(bool active) override;
  bool get() const override;

private:
  ioport_port_pin_t pin_;
  bool activeLow_;
  bool active_ = false;
};

class SynergyPwmOutput final : public hal::IPwmOutput {
public:
  explicit SynergyPwmOutput(const timer_instance_t &instance);

  void initialize() override;
  void setDutyCyclePermille(uint16_t dutyPermille) override;

private:
  const timer_instance_t &instance_;
};

class SynergyQuadratureEncoder final : public hal::IEncoder {
public:
  explicit SynergyQuadratureEncoder(const timer_instance_t &instance);

  void initialize() override;
  int32_t read() const override;

private:
  const timer_instance_t &instance_;
};

} // namespace platform::s5d5
