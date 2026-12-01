#pragma once

#include <stdint.h>

namespace conveyor_bootstrap {

enum MotorDirection {
    DIRECTION_STOP,
    DIRECTION_FORWARD,
    DIRECTION_REVERSE,
};

// 电机驱动封装：业务任务只调用命令接口，不直接操作 PWM 寄存器。
class MotorController {
public:
    void Init(int direction_pin_a, int direction_pin_b, int pwm_pin);
    void SetDirection(MotorDirection direction);
    void SetSpeedPercent(uint8_t percent);
    void EmergencyStop();

private:
    int pin_a_ = -1;
    int pin_b_ = -1;
    int pwm_pin_ = -1;
    uint8_t speed_percent_ = 0;
    MotorDirection direction_;
};

}  // namespace conveyor_bootstrap
