#ifndef PITCH_ACTUATOR_H
#define PITCH_ACTUATOR_H

#include <stdbool.h>
#include <stdint.h>

#include "robot_param.h"

/*=============================================================================
 * Pitch 执行器统一抽象接口
 * 支持：
 *   - PITCH_ACTUATOR_TYPE_GM6020 (1U): DJI GM6020（0x1FF 电压 / 0x1FE 电流）
 *   - PITCH_ACTUATOR_TYPE_DM4310 (2U): 达妙 DM-J4310 MIT 纯力矩模式（单位 N·m）
 * 通过 robot_param_omni_gimbal.h 中的 PITCH_ACTUATOR_TYPE 切换，上层控制与过洞逻辑零改动。
 *============================================================================*/

#ifndef PITCH_ACTUATOR_TYPE_GM6020
#define PITCH_ACTUATOR_TYPE_GM6020  1U
#endif

#ifndef PITCH_ACTUATOR_TYPE_DM4310
#define PITCH_ACTUATOR_TYPE_DM4310  2U
#endif

#ifndef PITCH_ACTUATOR_TYPE
#define PITCH_ACTUATOR_TYPE PITCH_ACTUATOR_TYPE_DM4310
#endif

/* GM6020 模式开关：0 = 0x1FF 电压模式，1 = 0x1FE 电流模式（切回 GM6020 时生效） */
#ifndef PITCH_GM6020_CURRENT_MODE
#define PITCH_GM6020_CURRENT_MODE   0U
#endif

typedef struct {
    uint8_t can_bus;
    uint8_t motor_id;           /* GM6020: 1..4；DM-J4310: ESC_ID (1..6) */
    int8_t direction;           /* +1 或 -1 */
    uint16_t zero_ecd;          /* GM6020 水平零位编码器值 [0, 8191] */
    float zero_rad;             /* DM-J4310 水平零位机械角 (rad) */
    float output_max;           /* 输出上限（GM6020 电压/电流，或 DM-J4310 力矩 N·m） */
    bool use_current_mode;      /* 仅 GM6020：false=0x1FF 电压，true=0x1FE 电流 */
    uint32_t state_cmd_period_ms; /* DM-J4310 使能/失能命令限频周期 (ms)，0 默认 100ms */
} PitchActuatorConfig_t;

typedef struct {
    float angle_rad;            /* 相对水平零位的机械角 (rad) */
    float vel_rad_s;            /* 机械角速度 (rad/s) */
    bool online;
} PitchActuatorFeedback_t;

void PitchActuatorInit(const PitchActuatorConfig_t *config);
bool PitchActuatorReadFeedback(PitchActuatorFeedback_t *out);
void PitchActuatorSetOutput(float cmd);
void PitchActuatorStop(void);

#endif /* PITCH_ACTUATOR_H */
