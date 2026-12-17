#ifndef BSP_CAN_H
#define BSP_CAN_H
#include "main.h"
HAL_StatusTypeDef CAN_SendStd(CAN_HandleTypeDef *hcan, uint32_t id,
                              uint8_t *data, uint8_t len);
#endif
