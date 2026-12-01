#include "motor_controller.h"

#include <Arduino.h>

namespace conveyor_bootstrap {

void MotorController::Init(int direction_pin_a, int direction_pin_b,
                           int pwm_pin) {
    pin_a_ = direction_pin_a;
    pin_b_ = direction_pin_b;
    pwm_pin_ = pwm_pin;

    pinMode(pin_a_, OUTPUT);
    pinMode(pin_b_, OUTPUT);
    ledcSetup(0, conveyor_config::kMotorPwmFrequencyHz,
              conveyor_config::kMotorPwmResolutionBits);
    ledcAttachPin(pwm_pin_, 0);
    EmergencyStop();
}

void MotorController::SetDirection(MotorDirection direction) {
    direction_ = direction;
    if (direction_ == DIRECTION_FORWARD) {
        digitalWrite(pin_a_, HIGH);
        digitalWrite(pin_b_, LOW);
    } else if (direction_ == DIRECTION_REVERSE) {
        digitalWrite(pin_a_, LOW);
        digitalWrite(pin_b_, HIGH);
    } else {
        digitalWrite(pin_a_, LOW);
        digitalWrite(pin_b_, LOW);
    }
}

void MotorController::SetSpeedPercent(uint8_t percent) {
    speed_percent_ = percent > 100 ? 100 : percent;
    const uint32_t max_duty = (1u << conveyor_config::kMotorPwmResolutionBits) - 1;
    ledcWrite(0, static_cast<uint32_t>(speed_percent_) * max_duty / 100u);
}

void MotorController::EmergencyStop() {
    direction_ = DIRECTION_STOP;
    speed_percent_ = 0;
    digitalWrite(pin_a_, LOW);
    digitalWrite(pin_b_, LOW);
    ledcWrite(0, 0);
}

}  // namespace conveyor_bootstrap
