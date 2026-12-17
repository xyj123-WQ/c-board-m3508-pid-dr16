#include "bsp_can.h"
static CAN_TxHeaderTypeDef TxHeader;
static uint32_t TxMailbox;
HAL_StatusTypeDef CAN_SendStd(CAN_HandleTypeDef *hcan, uint32_t id,
                              uint8_t *data, uint8_t len)
{
    TxHeader.StdId = id;
    TxHeader.ExtId = 0;
    TxHeader.IDE   = CAN_ID_STD;
    TxHeader.RTR   = CAN_RTR_DATA;
    TxHeader.DLC   = len;
    TxHeader.TransmitGlobalTime = DISABLE;
    if (HAL_CAN_GetTxMailboxesFreeLevel(hcan) == 0U)
        return HAL_BUSY;
    return HAL_CAN_AddTxMessage(hcan, &TxHeader, data, &TxMailbox);
}

