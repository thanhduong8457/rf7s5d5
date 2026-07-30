#include "app/encoder_manager.hpp"

#include "app/ceo.hpp"
#include "middleware/rtos.hpp"

namespace app {

EncoderManager::EncoderManager(hal::IEncoder &encoder) : encoder_(encoder) {}

void EncoderManager::initialize(CEO &director) {
  director_ = &director;
  queue_.create("Encoder queue");
  encoder_.initialize();
  lastRawCount_ = read();
}

bool EncoderManager::sendCommand(const EncoderCommand &command,
                                 uint32_t timeoutMs) {
  return queue_.send(command, timeoutMs);
}

int32_t EncoderManager::read() const { return encoder_.read(); }

int32_t EncoderManager::count() const {
  const middleware::CriticalSection lock;
  return count_;
}

int32_t EncoderManager::rpm() const {
  const middleware::CriticalSection lock;
  return rpm_;
}

RotationDirection EncoderManager::direction() const {
  const middleware::CriticalSection lock;
  return direction_;
}

void EncoderManager::run() {
  middleware::Tick lastWake = middleware::tickCount();
  EncoderCommand command{};

  for (;;) {
    while (queue_.receive(command, TX_NO_WAIT)) {
      processCommand(command);
    }

    sample();
    middleware::delayUntil(lastWake, samplePeriodMs_);
  }
}

void EncoderManager::processCommand(const EncoderCommand &command) {
  if (command.type == EncoderCommandType::SetSamplePeriod &&
      command.value >= static_cast<int32_t>(config::kMinControlLoopPeriodMs) &&
      command.value <= static_cast<int32_t>(config::kMaxControlLoopPeriodMs)) {
    samplePeriodMs_ = static_cast<uint32_t>(command.value);
  }
}

void EncoderManager::sample() {
  const int32_t rawCount = read();
  const int16_t delta = static_cast<int16_t>(rawCount - lastRawCount_);
  lastRawCount_ = rawCount;

  count_ += delta;
  rpm_ = calculateRpm(delta);
  direction_ = delta > 0   ? RotationDirection::Cw
               : delta < 0 ? RotationDirection::Ccw
                           : RotationDirection::Stopped;

  if (director_ != nullptr) {
    const SystemMessage message{SystemCommand::EncoderFeedback,
                                MessageSource::Encoder,
                                count_,
                                rpm_,
                                static_cast<int32_t>(direction_),
                                delta};
    (void)director_->sendEvent(message);
  }
}

int32_t EncoderManager::calculateRpm(int32_t delta) const {
  if (samplePeriodMs_ == 0U || config::kEncoderCountsPerRevolution <= 0) {
    return 0;
  }

  const int64_t signedRpm =
      (static_cast<int64_t>(delta) * 60000LL) /
      (static_cast<int64_t>(config::kEncoderCountsPerRevolution) *
       samplePeriodMs_);
  return signedRpm < 0 ? static_cast<int32_t>(-signedRpm)
                       : static_cast<int32_t>(signedRpm);
}

} // namespace app
