#include "tasks.h"

#include "motor_controller.h"

namespace conveyor_bootstrap {

void MotorTask(void* /*parameter*/) {
    MotorController motor;
    motor.Init(conveyor_config::kMotorPinA, conveyor_config::kMotorPinB,
               conveyor_config::kMotorPwmPin);

    for (;;) {
        MotorCommand command;
        if (xQueueReceive(xQueueMotorCommand, &command, portMAX_DELAY) !=
            pdTRUE) {
            continue;
        }
        switch (command.type) {
            case MOTOR_STOP:
                motor.EmergencyStop();
                break;
            case MOTOR_RUN_FORWARD:
                motor.SetDirection(DIRECTION_FORWARD);
                break;
            case MOTOR_SET_SPEED:
                motor.SetSpeedPercent(command.speed_percent);
                break;
            default:
                motor.EmergencyStop();
                break;
        }
        // 队列阻塞由 FreeRTOS 完成；任务本身不用 delay() 等待机械动作。
    }
}

}  // namespace conveyor_bootstrap
