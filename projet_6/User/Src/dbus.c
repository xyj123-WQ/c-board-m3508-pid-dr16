#include "dbus.h"
#include "usart.h" 
/* dbus.c */
volatile uint32_t dbus_cnt = 0;
volatile uint16_t dbus_size = 0;
RC_t rc;
uint8_t dbus_buf[18];
volatile uint32_t dbus_tick;
void DBUS_Start(void)
{
    HAL_UARTEx_ReceiveToIdle_DMA(&huart3, dbus_buf, 18);
}
void DBUS_Decode(uint8_t *b, RC_t *r)
{
    r->ch[0] = (int16_t)(((b[0] | b[1] << 8) & 0x07FF)) - 1024;
    r->ch[1] = (int16_t)(((b[1] >> 3 | b[2] << 5) & 0x07FF)) - 1024;
    r->ch[2] = (int16_t)(((b[2] >> 6 | b[3] << 2 | b[4] << 10) & 0x07FF)) - 1024;
    r->ch[3] = (int16_t)(((b[4] >> 1 | b[5] << 7) & 0x07FF)) - 1024;
    r->s1    = (b[5] >> 4) & 0x03;
    r->s2    = (b[5] >> 6) & 0x03;
    r->wheel = (int16_t)((b[16] | b[17] << 8)) - 1024;
}
uint8_t DBUS_Online(void)
{
    return (HAL_GetTick() - dbus_tick) < 100U;
}
/* HAL 回调：收到一帧或空闲时进入 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if (huart->Instance == USART3) {
		dbus_size = Size; 
        if (Size == 18U) {
            DBUS_Decode(dbus_buf, &rc);
            dbus_tick = HAL_GetTick();
			dbus_cnt++; 
        }
        HAL_UARTEx_ReceiveToIdle_DMA(&huart3, dbus_buf, 18);
    }
}
