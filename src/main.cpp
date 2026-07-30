#include "middleware/rtos.hpp"
#include "platform/s5d5/platform_board.hpp"

extern "C" {
#include "bsp_api.h"
#include "hal_data.h"
}

extern "C" void tx_application_define(void *firstUnusedMemory) {
  (void)firstUnusedMemory;

  g_hal_init();
  platform::IBoard &board = platform::selectedBoard();
  board.initialize();

  app::Application &application = board.application();
  application.initialize();
  if (!application.createTasks()) {
    middleware::halt();
  }
}

extern "C" int main() {
  __disable_irq();
  tx_kernel_enter();
  return 0;
}
