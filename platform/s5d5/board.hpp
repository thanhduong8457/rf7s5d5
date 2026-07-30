#pragma once

#include "app/application.hpp"
#include "app/ceo.hpp"
#include "app/encoder_manager.hpp"
#include "app/interface_manager.hpp"
#include "app/motor_controller.hpp"
#include "app/pid_manager.hpp"
#include "app/ui_manager.hpp"
#include "platform/common/board.hpp"
#include "platform/s5d5/drivers.hpp"

namespace platform::s5d5 {

class Board final : public platform::IBoard {
public:
  Board();

  void initialize() override;
  app::Application &application() override;

private:
  SynergyUart uart_;
  SynergyDigitalOutput statusLed_;
  SynergyPwmOutput motorPwm_;
  SynergyQuadratureEncoder motorEncoder_;

  app::InterfaceManager interface_;
  app::MotorController motor_;
  app::PidManager pid_;
  app::CEO director_;
  app::EncoderManager encoder_;
  app::UIManager ui_;
  app::Application application_;
};

} // namespace platform::s5d5
