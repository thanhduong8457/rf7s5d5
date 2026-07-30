#pragma once

#include <cstdint>

namespace app {

enum class SpeedControlState : uint8_t {
  Stopped,
  AwaitingFeedback,
  SoftStart,
  ClosedLoop,
  FeedbackFault,
};

class SpeedControlStateMachine {
public:
  void updateInputs(bool targetActive, bool feedbackHealthy, bool feedbackSeen);
  void setRampComplete(bool complete);
  void restart(bool targetActive, bool feedbackHealthy, bool feedbackSeen);

  SpeedControlState state() const;
  bool outputEnabled() const;

private:
  SpeedControlState state_ = SpeedControlState::Stopped;
};

} // namespace app
