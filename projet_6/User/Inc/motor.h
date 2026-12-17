#ifndef MOTOR_H
#define MOTOR_H
#include "main.h"
typedef struct {
    uint16_t angle;     /* 0~8191，转子机械角 */
    int16_t  speed;     /* 转子 rpm */
    int16_t  current;   /* 实际电流 */
    uint8_t  temp;      /* 温度 */
    int16_t  out;       /* 下发给电调的电流 */
} Motor_t;
extern Motor_t motor[4];
void C620_Send(int16_t i1, int16_t i2, int16_t i3, int16_t i4);
void Motor_Parse(uint32_t std_id, uint8_t *d);
#endif

