#include "platform/s5d5/board.hpp"

#include "platform/s5d5/platform_board.hpp"

namespace platform::s5d5 {

Board::Board()
    : uart_(g_uart_console), statusLed_(IOPORT_PORT_01_PIN_06, true),
      motorPwm_(g_motor_pwm), motorEncoder_(g_motor_encoder), interface_(uart_),
      motor_(motorPwm_), director_(interface_, motor_, pid_),
      encoder_(motorEncoder_), ui_(statusLed_),
      application_(director_, interface_, motor_, pid_, encoder_, ui_) {}

void Board::initialize() {
  // SystemInit has already configured clocks and generated pins through SSP.
}

app::Application &Board::application() { return application_; }

} // namespace platform::s5d5

namespace platform {

IBoard &selectedBoard() {
  static s5d5::Board board;
  return board;
}

} // namespace platform
