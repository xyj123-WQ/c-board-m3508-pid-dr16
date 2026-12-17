#include "control.h"
#include "motor.h"
#include "pid.h"
#include "dbus.h"
#include <math.h>
#define TEST_MODE 0
PID_t speed_pid;
float speed_target = 0.0f;
float target_angle = 0.0f;
static uint8_t  mode_last = 0;
static uint8_t  pos_inited = 0;
/* 位置环参数（先小后大） */
#define POS_KP       0.8f
#define SPEED_LIMIT  3000.0f
void Control_Init(void)
{
    /* Kp, Ki, Kd, 输出限幅, 积分限幅 —— 初值，按调试再改 */
    PID_Init(&speed_pid, 2.5f, 0.06f, 0.0f, 3000.0f, 5000.0f);
}
static float Angle_Err(float target, uint16_t angle)
{
    float err = target - (float)angle;
    if (err >  4096.0f) err -= 8192.0f;
    if (err < -4096.0f) err += 8192.0f;
    return err;
}
void Control_Update(void)
{
#if TEST_MODE
    /* ================= 测试模式 ================= */
    static uint32_t t0 = 0;
    static uint8_t  init = 0;
    if (!init) { t0 = HAL_GetTick(); init = 1; }

    float t = (HAL_GetTick() - t0) / 1000.0f;
    if      (t < 2.0f)  speed_target = 0.0f;
    else if (t < 7.0f)  speed_target = 1000.0f;
    else if (t < 12.0f) speed_target = -1000.0f;
    else { t0 = HAL_GetTick(); speed_target = 0.0f; }

    float cur = PID_Calc(&speed_pid, speed_target, (float)motor[0].speed);
    if (cur >  3000.0f) cur =  3000.0f;
    if (cur < -3000.0f) cur = -3000.0f;
    motor[0].out = (int16_t)cur;
    return;

#else
    /* ================= 正常模式 ================= */
    if (!DBUS_Online()) {
        motor[0].out = 0;
        speed_target = 0.0f;
        return;
    }

    uint8_t mode = rc.s1;
    if (mode != mode_last) {
        mode_last = mode;
        pos_inited = 0;
    }

    float tgt = 0.0f;
    if (mode == 1U) {
        tgt = (float)rc.ch[2] * 5.0f;
        if (fabsf(tgt) < 30.0f) tgt = 0.0f;
    }
    else if (mode == 3U) {
        if (!pos_inited) {
            target_angle = (float)motor[0].angle;
            pos_inited = 1;
        }
        if (rc.s2 == 1U)      target_angle = 2048.0f;
        else if (rc.s2 == 3U) target_angle = 4096.0f;

        float err = Angle_Err(target_angle, motor[0].angle);
        tgt = POS_KP * err;
        if (tgt >  SPEED_LIMIT) tgt =  SPEED_LIMIT;
        if (tgt < -SPEED_LIMIT) tgt = -SPEED_LIMIT;
    }
    else {
        tgt = 0.0f;
    }

    speed_target = tgt;
    float cur = PID_Calc(&speed_pid, tgt, (float)motor[0].speed);
    if (cur >  3000.0f) cur =  3000.0f;
    if (cur < -3000.0f) cur = -3000.0f;
    motor[0].out = (int16_t)cur;
#endif
}
