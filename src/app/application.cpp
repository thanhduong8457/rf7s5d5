#include "app/application.hpp"

#include <cstdint>

namespace app {
namespace {

Application *applicationFromInput(ULONG input) {
  return reinterpret_cast<Application *>(static_cast<uintptr_t>(input));
}

void directorTaskEntry(ULONG input) {
  applicationFromInput(input)->director().run();
}

void interfaceTaskEntry(ULONG input) {
  applicationFromInput(input)->interface().run();
}

void motorTaskEntry(ULONG input) { applicationFromInput(input)->motor().run(); }

void pidTaskEntry(ULONG input) { applicationFromInput(input)->pid().run(); }

void encoderTaskEntry(ULONG input) {
  applicationFromInput(input)->encoder().run();
}

void uiTaskEntry(ULONG input) { applicationFromInput(input)->ui().run(); }

template <std::size_t StackWords>
bool createThread(TX_THREAD &thread, const char *name, void (*entry)(ULONG),
                  Application *application,
                  std::array<ULONG, StackWords> &stack, uint32_t priority) {
  return TX_SUCCESS ==
         tx_thread_create(
             &thread, const_cast<char *>(name), entry,
             static_cast<ULONG>(reinterpret_cast<uintptr_t>(application)),
             stack.data(), static_cast<ULONG>(sizeof(stack)),
             static_cast<UINT>(priority), static_cast<UINT>(priority), 1U,
             TX_AUTO_START);
}

} // namespace

Application::Application(CEO &director, InterfaceManager &interface,
                         MotorController &motor, PidManager &pid,
                         EncoderManager &encoder, UIManager &ui)
    : director_(director), interface_(interface), motor_(motor), pid_(pid),
      encoder_(encoder), ui_(ui) {}

void Application::initialize() {
  ui_.initialize();
  director_.initialize(ui_, encoder_);
  interface_.initialize(director_);
  motor_.initialize();
  pid_.initialize(director_);
  encoder_.initialize(director_);
}

bool Application::createTasks() {
  return createThread(directorThread_, "Director", directorTaskEntry, this,
                      directorStack_, config::kDirectorTaskPriority) &&
         createThread(interfaceThread_, "Interface", interfaceTaskEntry, this,
                      interfaceStack_, config::kInterfaceTaskPriority) &&
         createThread(motorThread_, "Motor", motorTaskEntry, this, motorStack_,
                      config::kMotorTaskPriority) &&
         createThread(pidThread_, "PID", pidTaskEntry, this, pidStack_,
                      config::kPidTaskPriority) &&
         createThread(encoderThread_, "Encoder", encoderTaskEntry, this,
                      encoderStack_, config::kEncoderTaskPriority) &&
         createThread(uiThread_, "UI", uiTaskEntry, this, uiStack_,
                      config::kUiTaskPriority);
}

CEO &Application::director() { return director_; }

InterfaceManager &Application::interface() { return interface_; }

MotorController &Application::motor() { return motor_; }

PidManager &Application::pid() { return pid_; }

EncoderManager &Application::encoder() { return encoder_; }

UIManager &Application::ui() { return ui_; }

} // namespace app
