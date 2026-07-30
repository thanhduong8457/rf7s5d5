#pragma once

#include <cstdint>

#include "app/speed_control_state_machine.hpp"

namespace app {

enum class SystemCommand : uint8_t {
  SetTargetRpm = 1,
  StopMotor,
  EncoderFeedback,
  PidOutput,
  StatusRequest,
  SetKp,
  SetKi,
  SetKd,
  SetSampleTime,
  GetTargetRpm,
  GetKp,
  GetKi,
  GetKd,
  GetSampleTime,
  SaveConfig,
  LoadConfig,
  ResetPid,
  ServiceModeEntered,
  ServiceModeExited,
  SettingSucceeded,
  SettingFailed,
  InvalidCommand,
};

enum class MessageSource : uint8_t {
  Interface = 1,
  Director,
  Motor,
  Encoder,
  Pid,
};

enum class RotationDirection : int8_t {
  Stopped = 0,
  Cw = 1,
  Ccw = -1,
};

enum class MotorCommandType : uint8_t {
  SetDuty = 1,
  Enable,
  Disable,
};

enum class PidCommandType : uint8_t {
  SetTargetRpm = 1,
  SetActualRpm,
  SetKp,
  SetKi,
  SetKd,
  SetControlPeriod,
  Reset,
};

enum class EncoderCommandType : uint8_t {
  SetSamplePeriod = 1,
};

struct SystemMessage {
  SystemCommand cmd;
  MessageSource source;
  int32_t value;
  int32_t aux = 0;
  int32_t extra = 0;
  int32_t detail = 0;
  int32_t detail2 = 0;
};

struct MotorCommand {
  MotorCommandType type;
  int32_t value;
};

struct PidCommand {
  PidCommandType type;
  int32_t value;
};

struct EncoderCommand {
  EncoderCommandType type;
  int32_t value;
};

struct EncoderFeedback {
  int32_t count;
  int32_t delta;
  int32_t rpm;
  RotationDirection direction;
};

struct SystemStatus {
  int32_t currentRpm = 0;
  int32_t targetRpm = 0;
  int32_t pwmDutyPermille = 0;
  RotationDirection direction = RotationDirection::Stopped;
  int32_t kp = 0;
  int32_t ki = 0;
  int32_t kd = 0;
  int32_t pidOutput = 0;
  int32_t encoderCount = 0;
  SpeedControlState controlState = SpeedControlState::Stopped;
  bool controllerEnabled = false;
  bool encoderFeedbackHealthy = false;
};

enum class InterfaceEventType : uint8_t {
  CommandOk = 1,
  ManagerBusy,
  Unsupported,
  Status,
};

struct InterfaceEvent {
  InterfaceEventType type;
  SystemCommand command = SystemCommand::InvalidCommand;
  int32_t value = 0;
  int32_t aux = 0;
  int32_t extra = 0;
  int32_t detail = 0;
  int32_t detail2 = 0;
  SystemStatus status{};
};

} // namespace app
