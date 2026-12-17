#include "motor.h"
#include "bsp_can.h"
#include "can.h"  
Motor_t motor[4];
void C620_Send(int16_t i1, int16_t i2, int16_t i3, int16_t i4)
{
    uint8_t d[8];
    d[0] = (uint8_t)(i1 >> 8); d[1] = (uint8_t)i1;
    d[2] = (uint8_t)(i2 >> 8); d[3] = (uint8_t)i2;
    d[4] = (uint8_t)(i3 >> 8); d[5] = (uint8_t)i3;
    d[6] = (uint8_t)(i4 >> 8); d[7] = (uint8_t)i4;
    (void)CAN_SendStd(&hcan1, 0x200, d, 8);
}
void Motor_Parse(uint32_t std_id, uint8_t *d)
{
    uint8_t idx = (uint8_t)(std_id - 0x201U);
    if (idx > 3U) return;
    motor[idx].angle   = (uint16_t)((d[0] << 8) | d[1]);
    motor[idx].speed   = (int16_t)((d[2] << 8) | d[3]);
    motor[idx].current = (int16_t)((d[4] << 8) | d[5]);
    motor[idx].temp    = d[6];
}

