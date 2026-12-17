#ifndef PID_H
#define PID_H
typedef struct {
    float kp, ki, kd;
    float integral, last_err;
    float out_max, i_max;
} PID_t;
void  PID_Init(PID_t *p, float kp, float ki, float kd,
               float out_max, float i_max);
float PID_Calc(PID_t *p, float target, float measure);
#endif
