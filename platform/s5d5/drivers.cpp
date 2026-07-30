#include "platform/s5d5/drivers.hpp"

#include <cstdint>

#include "middleware/rtos.hpp"

namespace {

platform::s5d5::SynergyUart *g_consoleUart = nullptr;

void requireSuccess(ssp_err_t result) {
  if (SSP_SUCCESS != result) {
    middleware::halt();
  }
}

} // namespace

extern "C" void g_uart_console_callback(uart_callback_args_t *args) {
  if (g_consoleUart != nullptr && args != nullptr) {
    g_consoleUart->handleCallback(*args);
  }
}

namespace platform::s5d5 {

SynergyUart::SynergyUart(const uart_instance_t &instance)
    : instance_(instance) {
  g_consoleUart = this;
}

void SynergyUart::initialize() {
  if (initialized_) {
    return;
  }

  if (TX_SUCCESS != tx_semaphore_create(&transmitComplete_,
                                        const_cast<char *>("UART TX complete"),
                                        0U)) {
    middleware::halt();
  }

  requireSuccess(instance_.p_api->open(instance_.p_ctrl, instance_.p_cfg));
  initialized_ = true;
}

void SynergyUart::setRxSink(hal::IUartRxSink *sink) { sink_ = sink; }

void SynergyUart::send(char ch) {
  if (!initialized_) {
    return;
  }

  transmitByte_ = static_cast<uint8_t>(ch);
  requireSuccess(instance_.p_api->write(instance_.p_ctrl, &transmitByte_, 1U));
  if (TX_SUCCESS != tx_semaphore_get(&transmitComplete_,
                                     middleware::millisecondsToTicks(100U))) {
    middleware::halt();
  }
}

void SynergyUart::send(const char *text) {
  if (text == nullptr) {
    return;
  }

  while (*text != '\0') {
    send(*text++);
  }
}

void SynergyUart::handleCallback(const uart_callback_args_t &args) {
  if (args.event == UART_EVENT_RX_CHAR && sink_ != nullptr) {
    (void)sink_->onRxByteFromIsr(static_cast<uint8_t>(args.data), nullptr);
  } else if (args.event == UART_EVENT_TX_COMPLETE) {
    (void)tx_semaphore_put(&transmitComplete_);
  }
}

SynergyDigitalOutput::SynergyDigitalOutput(ioport_port_pin_t pin,
                                           bool activeLow)
    : pin_(pin), activeLow_(activeLow) {}

void SynergyDigitalOutput::initialize() { set(false); }

void SynergyDigitalOutput::set(bool active) {
  const bool physicalHigh = activeLow_ ? !active : active;
  requireSuccess(g_ioport.p_api->pinWrite(
      pin_, physicalHigh ? IOPORT_LEVEL_HIGH : IOPORT_LEVEL_LOW));
  active_ = active;
}

bool SynergyDigitalOutput::get() const { return active_; }

SynergyPwmOutput::SynergyPwmOutput(const timer_instance_t &instance)
    : instance_(instance) {}

void SynergyPwmOutput::initialize() {
  requireSuccess(instance_.p_api->open(instance_.p_ctrl, instance_.p_cfg));
  setDutyCyclePermille(0U);
  requireSuccess(instance_.p_api->start(instance_.p_ctrl));
}

void SynergyPwmOutput::setDutyCyclePermille(uint16_t dutyPermille) {
  if (dutyPermille > 1000U) {
    dutyPermille = 1000U;
  }

  requireSuccess(instance_.p_api->dutyCycleSet(
      instance_.p_ctrl, static_cast<timer_size_t>(dutyPermille) * 100U,
      TIMER_PWM_UNIT_PERCENT_X_1000, 0U));
}

SynergyQuadratureEncoder::SynergyQuadratureEncoder(
    const timer_instance_t &instance)
    : instance_(instance) {}

void SynergyQuadratureEncoder::initialize() {
  requireSuccess(instance_.p_api->open(instance_.p_ctrl, instance_.p_cfg));

  auto *control = static_cast<gpt_instance_ctrl_t *>(instance_.p_ctrl);
  auto *gpt = static_cast<R_GPTA0_Type *>(control->p_reg);

  // GPT phase-counting mode 1: all four quadrature edges are counted.
  gpt->GTCR = 0U;
  gpt->GTUPSR = 0x00006900U;
  gpt->GTDNSR = 0x00009600U;
  gpt->GTCNT = 0U;
  gpt->GTPR = 0x0000FFFFU;
  gpt->GTSSR_b.CSTRT = 1U;
  gpt->GTPSR_b.CSTOP = 1U;
  gpt->GTIOR_b.NFAEN = 1U;
  gpt->GTIOR_b.NFBEN = 1U;
  gpt->GTCR_b.CST = 1U;
}

int32_t SynergyQuadratureEncoder::read() const {
  timer_size_t count = 0U;
  requireSuccess(instance_.p_api->counterGet(instance_.p_ctrl, &count));
  return static_cast<int32_t>(count & 0xFFFFU);
}

} // namespace platform::s5d5
