#include "pid.h"
void PID_Init(PID_t *p, float kp, float ki, float kd,
              float out_max, float i_max)
{
    p->kp = kp; p->ki = ki; p->kd = kd;
    p->out_max = out_max;
    p->i_max   = i_max;
    p->integral = 0.0f;
    p->last_err = 0.0f;
}
float PID_Calc(PID_t *p, float target, float measure)
{
    float err = target - measure;
    p->integral += err;
    if (p->integral >  p->i_max) p->integral =  p->i_max;
    if (p->integral < -p->i_max) p->integral = -p->i_max;
    float out = p->kp * err
              + p->ki * p->integral
              + p->kd * (err - p->last_err);
    p->last_err = err;
    if (out >  p->out_max) out =  p->out_max;
    if (out < -p->out_max) out = -p->out_max;
    return out;
}
