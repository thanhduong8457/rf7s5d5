#pragma once

#include <array>
#include <cstdint>

#include "app/app_config.hpp"
#include "app/ceo.hpp"
#include "app/encoder_manager.hpp"
#include "app/interface_manager.hpp"
#include "app/motor_controller.hpp"
#include "app/pid_manager.hpp"
#include "app/ui_manager.hpp"

extern "C" {
#include "tx_api.h"
}

namespace app {

class Application {
public:
  Application(CEO &director, InterfaceManager &interface,
              MotorController &motor, PidManager &pid, EncoderManager &encoder,
              UIManager &ui);

  void initialize();
  bool createTasks();

  CEO &director();
  InterfaceManager &interface();
  MotorController &motor();
  PidManager &pid();
  EncoderManager &encoder();
  UIManager &ui();

private:
  template <std::size_t Bytes>
  using Stack = std::array<ULONG, (Bytes + sizeof(ULONG) - 1U) / sizeof(ULONG)>;

  CEO &director_;
  InterfaceManager &interface_;
  MotorController &motor_;
  PidManager &pid_;
  EncoderManager &encoder_;
  UIManager &ui_;

  TX_THREAD directorThread_{};
  TX_THREAD interfaceThread_{};
  TX_THREAD motorThread_{};
  TX_THREAD pidThread_{};
  TX_THREAD encoderThread_{};
  TX_THREAD uiThread_{};

  Stack<config::kDirectorTaskStackBytes> directorStack_{};
  Stack<config::kInterfaceTaskStackBytes> interfaceStack_{};
  Stack<config::kMotorTaskStackBytes> motorStack_{};
  Stack<config::kPidTaskStackBytes> pidStack_{};
  Stack<config::kEncoderTaskStackBytes> encoderStack_{};
  Stack<config::kUiTaskStackBytes> uiStack_{};
};

} // namespace app
