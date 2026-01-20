/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    fdcan.c
  * @brief   This file provides code for the configuration
  *          of the FDCAN instances.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "fdcan.h"

/* USER CODE BEGIN 0 */
#include <stdio.h>
#include <string.h>
#include "cmsis_os2.h"

typedef struct {
    SteeringData_t steering;
    uint8_t steeringUpdated; // New data flag
    HeatingData_t heating;
    uint8_t heatingUpdated;
    AirCompData_t airComp;
    uint8_t airCompUpdated;
    Brake_Rx_t brake;
    uint8_t brakeUpdated;
    DCDC_Rx_t dcdc;
    uint8_t dcdcUpdated;
} CAN_Internal_State_t;

static volatile CAN_Internal_State_t appData = {0};

static DCDC_Tx_t dcdcTxData;
static HeatingData_t heatingData;
static AirCompData_t airCompData;
static Brake_Rx_t brakeData;

extern osThreadId_t CanRxTask;

/* USER CODE END 0 */

FDCAN_HandleTypeDef hfdcan1;

/* FDCAN1 init function */
void MX_FDCAN1_Init(void)
{

  /* USER CODE BEGIN FDCAN1_Init 0 */
	FDCAN_FilterTypeDef sFilterConfig; // the required filter ID can be found in the struct
  /* USER CODE END FDCAN1_Init 0 */

  /* USER CODE BEGIN FDCAN1_Init 1 */

  /* USER CODE END FDCAN1_Init 1 */
	hfdcan1.Instance = FDCAN1;
	  hfdcan1.Init.FrameFormat = FDCAN_FRAME_FD_NO_BRS;
	  hfdcan1.Init.Mode = FDCAN_MODE_NORMAL; // FDCAN_MODE_INTERNAL_LOOPBACK; // FDCAN_MODE_NORMAL;
	  hfdcan1.Init.AutoRetransmission = ENABLE;
	  hfdcan1.Init.TransmitPause = DISABLE;
	  hfdcan1.Init.ProtocolException = DISABLE;
	  hfdcan1.Init.NominalPrescaler = 1;
	  hfdcan1.Init.NominalSyncJumpWidth = 1;
	  hfdcan1.Init.NominalTimeSeg1 = 41;
	  hfdcan1.Init.NominalTimeSeg2 = 38;
	  hfdcan1.Init.DataPrescaler = 1;
	  hfdcan1.Init.DataSyncJumpWidth = 1;
	  hfdcan1.Init.DataTimeSeg1 = 1;
	  hfdcan1.Init.DataTimeSeg2 = 1;
	  hfdcan1.Init.MessageRAMOffset = 0;
	  hfdcan1.Init.StdFiltersNbr = 1;
	  hfdcan1.Init.ExtFiltersNbr = 0;
	  hfdcan1.Init.RxFifo0ElmtsNbr = 8;
	  hfdcan1.Init.RxFifo0ElmtSize = FDCAN_DATA_BYTES_8;
	  hfdcan1.Init.RxFifo1ElmtsNbr = 0;
	  hfdcan1.Init.RxFifo1ElmtSize = FDCAN_DATA_BYTES_8;
	  hfdcan1.Init.RxBuffersNbr = 1;
	  hfdcan1.Init.RxBufferSize = FDCAN_DATA_BYTES_8;
	  hfdcan1.Init.TxEventsNbr = 0;
	  hfdcan1.Init.TxBuffersNbr = 1;
	  hfdcan1.Init.TxFifoQueueElmtsNbr = 10;
	  hfdcan1.Init.TxFifoQueueMode = FDCAN_TX_FIFO_OPERATION;
	  hfdcan1.Init.TxElmtSize = FDCAN_DATA_BYTES_8;
	  if (HAL_FDCAN_Init(&hfdcan1) != HAL_OK)
	  {
		Error_Handler();
	  }
	  HAL_GPIO_TogglePin(USR_LED_1_GPIO_Port, USR_LED_1_Pin);
	  /* USER CODE BEGIN FDCAN1_Init 2 */
	  FDCAN_FilterTypeDef sFilter = {0};

	  // Route standard ID 0x123 to FIFO0
	  sFilter.IdType = FDCAN_EXTENDED_ID;
	  sFilter.FilterIndex = 0;
	  sFilter.FilterType = FDCAN_FILTER_MASK;
	  sFilter.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
	  sFilter.FilterID1 = RX_CAN_MSG_MASK;   // ID
	  sFilter.FilterID2 = 0x1FFFFFFF;   // mask: all bits must match

	  if (HAL_FDCAN_ConfigFilter(&hfdcan1, &sFilter) != HAL_OK)
	  {
		Error_Handler();
	  }

	  sFilterConfig.IdType = FDCAN_STANDARD_ID;
	  sFilterConfig.FilterIndex = 0; // Standard Filter Index 0
	  sFilterConfig.FilterType = FDCAN_FILTER_MASK;
	  sFilterConfig.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
	  sFilterConfig.FilterID1 = RX_STD_CAN_MSG_MASK;
	  sFilterConfig.FilterID2 = 0x7FF; // Exact match mask

	  if (HAL_FDCAN_ConfigFilter(&hfdcan1, &sFilterConfig) != HAL_OK)
	  {
		Error_Handler();
	  }

	  if (HAL_FDCAN_Start(&hfdcan1) != HAL_OK)
	  {
		Error_Handler();
	  }
//	  HAL_FDCAN_ActivateNotification(&hfdcan1, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0);
//
//	  HAL_FDCAN_ActivateNotification(&hfdcan1,
//	      FDCAN_IT_TX_COMPLETE | FDCAN_IT_BUS_OFF | FDCAN_IT_ERROR_PASSIVE | FDCAN_IT_ERROR_WARNING,
//	      0);
//
//	  if (HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan1, &txh, txd) != HAL_OK)
//	  {
//		Error_Handler();
//	  }
  /* USER CODE END FDCAN1_Init 2 */

}

static uint32_t HAL_RCC_FDCAN_CLK_ENABLED=0;

void HAL_FDCAN_MspInit(FDCAN_HandleTypeDef* fdcanHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(fdcanHandle->Instance==FDCAN1)
  {
  /* USER CODE BEGIN FDCAN1_MspInit 0 */

  /* USER CODE END FDCAN1_MspInit 0 */
    /* FDCAN1 clock enable */
    HAL_RCC_FDCAN_CLK_ENABLED++;
    if(HAL_RCC_FDCAN_CLK_ENABLED==1){
      __HAL_RCC_FDCAN_CLK_ENABLE();
    }

    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**FDCAN1 GPIO Configuration
    PB9     ------> FDCAN1_TX
    PA11     ------> FDCAN1_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF9_FDCAN1;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_11;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF9_FDCAN1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = FDCAN1_STB_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    HAL_GPIO_WritePin(FDCAN1_STB_GPIO_Port, FDCAN1_STB_Pin, GPIO_PIN_RESET);

    /* FDCAN1 interrupt Init */
    HAL_NVIC_SetPriority(FDCAN1_IT0_IRQn, 7, 0);
    HAL_NVIC_EnableIRQ(FDCAN1_IT0_IRQn);
    HAL_NVIC_SetPriority(FDCAN1_IT1_IRQn, 7, 0);
    HAL_NVIC_EnableIRQ(FDCAN1_IT1_IRQn);
  /* USER CODE BEGIN FDCAN1_MspInit 1 */

  /* USER CODE END FDCAN1_MspInit 1 */
  }
  else if(fdcanHandle->Instance==FDCAN2)
  {
  /* USER CODE BEGIN FDCAN2_MspInit 0 */

  /* USER CODE END FDCAN2_MspInit 0 */
    /* FDCAN2 clock enable */
    HAL_RCC_FDCAN_CLK_ENABLED++;
    if(HAL_RCC_FDCAN_CLK_ENABLED==1){
      __HAL_RCC_FDCAN_CLK_ENABLE();
    }

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**FDCAN2 GPIO Configuration
    PB5     ------> FDCAN2_RX
    PB13     ------> FDCAN2_TX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_5|GPIO_PIN_13;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF9_FDCAN2;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* FDCAN2 interrupt Init */
    HAL_NVIC_SetPriority(FDCAN2_IT0_IRQn, 7, 0);
    HAL_NVIC_EnableIRQ(FDCAN2_IT0_IRQn);
    HAL_NVIC_SetPriority(FDCAN2_IT1_IRQn, 7, 0);
    HAL_NVIC_EnableIRQ(FDCAN2_IT1_IRQn);
  /* USER CODE BEGIN FDCAN2_MspInit 1 */

  /* USER CODE END FDCAN2_MspInit 1 */
  }
}

void HAL_FDCAN_MspDeInit(FDCAN_HandleTypeDef* fdcanHandle)
{

  if(fdcanHandle->Instance==FDCAN1)
  {
  /* USER CODE BEGIN FDCAN1_MspDeInit 0 */

  /* USER CODE END FDCAN1_MspDeInit 0 */
    /* Peripheral clock disable */
    HAL_RCC_FDCAN_CLK_ENABLED--;
    if(HAL_RCC_FDCAN_CLK_ENABLED==0){
      __HAL_RCC_FDCAN_CLK_DISABLE();
    }

    /**FDCAN1 GPIO Configuration
    PB9     ------> FDCAN1_TX
    PA11     ------> FDCAN1_RX
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_9);

    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_11);

    /* FDCAN1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(FDCAN1_IT0_IRQn);
    HAL_NVIC_DisableIRQ(FDCAN1_IT1_IRQn);
  /* USER CODE BEGIN FDCAN1_MspDeInit 1 */

  /* USER CODE END FDCAN1_MspDeInit 1 */
  }
  else if(fdcanHandle->Instance==FDCAN2)
  {
  /* USER CODE BEGIN FDCAN2_MspDeInit 0 */

  /* USER CODE END FDCAN2_MspDeInit 0 */
    /* Peripheral clock disable */
    HAL_RCC_FDCAN_CLK_ENABLED--;
    if(HAL_RCC_FDCAN_CLK_ENABLED==0){
      __HAL_RCC_FDCAN_CLK_DISABLE();
    }

    /**FDCAN2 GPIO Configuration
    PB5     ------> FDCAN2_RX
    PB13     ------> FDCAN2_TX
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_5|GPIO_PIN_13);

    /* FDCAN2 interrupt Deinit */
    HAL_NVIC_DisableIRQ(FDCAN2_IT0_IRQn);
    HAL_NVIC_DisableIRQ(FDCAN2_IT1_IRQn);
  /* USER CODE BEGIN FDCAN2_MspDeInit 1 */

  /* USER CODE END FDCAN2_MspDeInit 1 */
  }
}


/* USER CODE BEGIN 1 */

// Extract uint16 from Little Endian byte stream
static inline uint16_t Unpack_UInt16(const uint8_t* data, uint8_t index) {
    return (uint16_t)data[index] | ((uint16_t)data[index + 1] << 8);
}

static inline uint16_t Unpack_UInt16_BE(const uint8_t* data, uint8_t index) {
    // Take byte at 'index' as High Byte (<< 8), next byte as Low Byte
    return ((uint16_t)data[index] << 8) | (uint16_t)data[index + 1];
}

/* --- DISPATCHER (Parses raw bytes into Structs) --- */
static void CAN_Dispatcher(uint32_t id, uint8_t* data, uint32_t len) {
    switch(id) {
        case STEERING_RX:
            // if(len < 8) return; // Safety check

            // Parse raw bytes into semantic variables
            appData.steering.flowRate       = Unpack_UInt16(data, 2);
            appData.steering.pressureHighSide = Unpack_UInt16(data, 4);
            appData.steering.pressureLowSide  = Unpack_UInt16(data, 6);

            appData.steeringUpdated = true;

            // Debug LED to confirm receipt
            HAL_GPIO_TogglePin(USR_LED_1_GPIO_Port, USR_LED_1_Pin);
            break;

        case HEATING_RX:
        	appData.heating.status = (uint8_t) data[0] & 0x07;
        	appData.heating.coolantOutTemp = (uint8_t) data[2];
        	appData.heating.actualCurrent = (uint8_t) data[6];

        	appData.heatingUpdated = true;
        	break;

        case AIRCOMP_RX:
        	appData.airComp.airCompTorque = data[0];
        	appData.airComp.airCompTractVolt = Unpack_UInt16(data, 1);
        	appData.airComp.airCompPower = Unpack_UInt16(data, 2);
        	appData.airCompUpdated = true;
        	break;
        case AIRCOMP_RX_PRESS_BRAKE_REAR:
        	appData.brake.rearPressure = Unpack_UInt16(data, 0);
			appData.brakeUpdated = true;
        	break;

        case DCDC_RX: // 0x26A

			// 1. LV Current (Start Bit 48 = Byte 6)
			// It is 16-bit Big Endian, so we use the BE helper on Byte 6 & 7
			appData.dcdc.lvCurrent = Unpack_UInt16_BE(data, 5);

			// 2. LV Voltage (Start Bit 16 = Byte 2)
			// It is 8-bit, so we just read the byte directly.
			appData.dcdc.lvVoltage = data[2];

			appData.dcdcUpdated = true;
			break;
        default:
            break;
    }
}

void CanRecv(void *arg)
{
	FDCAN_RxHeaderTypeDef header;
	uint8_t data[64];
	const uint32_t taskPeriod = 1000;
	uint32_t tick = osKernelGetTickCount();

	while(1)
	{
		tick += taskPeriod;
		osDelayUntil(tick);

		int processed = 0;

		while (processed < 10 &&
			   HAL_FDCAN_GetRxFifoFillLevel(&hfdcan1, FDCAN_RX_FIFO0) > 0)
		{
			if (HAL_FDCAN_GetRxMessage(&hfdcan1, FDCAN_RX_FIFO0, &header, data) != HAL_OK)
				break;

			CAN_Dispatcher(header.Identifier, data, 8);
			processed++;
		}
		if (HAL_FDCAN_GetRxFifoFillLevel(&hfdcan1, FDCAN_RX_FIFO0) > 0) {
		    osDelay(1);   // give time back deterministically
		}
	}
}

void FDCAN_TxFrame(uint8_t *txd, uint32_t fid, bool extended, uint32_t dlc)
{
    FDCAN_TxHeaderTypeDef txh = {0};
//    uint8_t txd[8] = {0};

    txh.Identifier = fid;
    txh.IdType = (extended == true ? FDCAN_EXTENDED_ID : FDCAN_STANDARD_ID);
    txh.TxFrameType = FDCAN_DATA_FRAME;
    txh.DataLength = dlc;
    txh.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
    txh.BitRateSwitch = FDCAN_BRS_OFF;
    txh.FDFormat = FDCAN_CLASSIC_CAN;
    txh.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
    txh.MessageMarker = 0;

    HAL_StatusTypeDef st = HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan1, &txh, txd);

    if (st == HAL_OK) {
        HAL_GPIO_TogglePin(USR_LED_1_GPIO_Port, USR_LED_1_Pin); // queued OK
    } else {
        // queued failed (Tx FIFO full / not started / etc.)
    	HAL_GPIO_TogglePin(USR_LED_1_GPIO_Port, USR_LED_1_Pin);
    }
}

void CanTx(void *arg)
{
	const uint32_t taskPeriod = 100;
	uint32_t tick = osKernelGetTickCount();
	uint32_t primask;

	while(1) {
		tick += taskPeriod;
		osDelayUntil(tick);
		if (HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan1) > 0)
		{
			 FDCAN_TxFrame(dcdcTxData.txBuffer, DCDC_TX, false, FDCAN_DLC_BYTES_3);
		}
		if (HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan1) > 0)
		{
			 FDCAN_TxFrame(airCompData.txBuffer, AIRCOMP_TX, true, FDCAN_DLC_BYTES_8);
		}
		if (HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan1) > 0)
		{
			 FDCAN_TxFrame(heatingData.txBuffer, HEATING_TX, false, FDCAN_DLC_BYTES_8);
		}
		if (HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan1) > 0)
		{
			 FDCAN_TxFrame(TxMessages.steering, STEERING_ENABLE, true, FDCAN_DLC_BYTES_8);
		}
	}
}

void Hysterisis(void *Arg) {
    const uint32_t taskPeriod = 100; // Run every 100ms
    uint32_t tick = osKernelGetTickCount();

    // Track the current command state locally to avoid unnecessary writes
    // 0 = OFF, 1 = ON
    uint8_t currentCommand = 0;

    while(1) {
        tick += taskPeriod;
        osDelayUntil(tick);

        if(airCompData.airCompToggle == 1) {

			// 1. Snapshot the data
			// We read these into local variables to ensure they don't change mid-logic
			uint16_t currentPressure = (appData.brake.rearPressure  * 0.001);
			uint16_t minLimit = brakeData.min;
			uint16_t maxLimit = brakeData.max;

			// 2. Safety Check: Invalid Limits
			// If limits are 0 (uninitialized) or swapped, Force OFF for safety.
			if (maxLimit <= minLimit || maxLimit == 0) {
				if (currentCommand != 0) {
					CAN_SetAirCompStatus(0);
					currentCommand = 0;
				}
				continue; // Skip the rest of the loop
			}

			// 3. Hysteresis Logic
			// CASE A: Pressure is TOO LOW -> Turn ON
			if (currentPressure <= minLimit) {
				// Only send command if we aren't already ON
				if (currentCommand != 1) {
					CAN_SetAirCompStatus(1);
					currentCommand = 1;
					appData.airComp.hysterisis = 1;
				}
			}
			// CASE B: Pressure is TOO HIGH -> Turn OFF
			else if (currentPressure >= maxLimit) {
				// Only send command if we aren't already OFF
				if (currentCommand != 0) {
					CAN_SetAirCompStatus(0);
					currentCommand = 0;
					appData.airComp.hysterisis = 0;
				}
			}
			// CASE C: Deadband (min < pressure < max)
			// DO NOTHING. The system maintains its previous state (Memory Effect).
        }
    }
}

bool CAN_GetHeatingData(HeatingData_t* out) {
    // 1. Check if we even have new data
    if(!appData.heatingUpdated) return false;

    // 2. CRITICAL SECTION: Disable IRQs to prevent "tearing"
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    // 3. Copy the data struct
    *out = (HeatingData_t)appData.heating; // Explicit cast to remove volatile warning
    appData.heatingUpdated = false;         // Reset flag

    // 4. Restore IRQs
    __set_PRIMASK(primask);
    return true;
}

bool CAN_GetAirCompData(AirCompData_t* out) {
    // 1. Check if we even have new data
    if(!appData.airCompUpdated) return false;

    // 2. CRITICAL SECTION: Disable IRQs to prevent "tearing"
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    // 3. Copy the data struct
    *out = (AirCompData_t)appData.airComp; // Explicit cast to remove volatile warning
    appData.airCompUpdated = false;         // Reset flag

    // 4. Restore IRQs
    __set_PRIMASK(primask);
    return true;
}

bool CAN_GetBrakeData(Brake_Rx_t* out) {
    if(!appData.brakeUpdated) return false;

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    *out = (Brake_Rx_t)appData.brake;
    appData.brakeUpdated = false;

    __set_PRIMASK(primask);
    return true;
}

bool CAN_GetDCDCData(DCDC_Rx_t* out) {
    if(!appData.dcdcUpdated) return false;

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    *out = (DCDC_Rx_t)appData.dcdc;
    appData.dcdcUpdated = false;

    __set_PRIMASK(primask);
    return true;
}

void updateTxBuffers(uint8_t *buffer, uint32_t id)
{
	uint32_t primask = __get_PRIMASK();
	__disable_irq();
	switch(id) {
		case STEERING_ENABLE:
			memcpy(TxMessages.steering, buffer, 8);
			break;

		case AIRCOMP_TX:
			airCompData.txBuffer = buffer;
			break;

		case HEATING_TX:
			memcpy(heatingData.txBuffer, buffer, 8);
			break;
		default:
			break;
	}
	__set_PRIMASK(primask);
}

void CAN_SetDCDCStatus(uint8_t status) {
	uint32_t primask = __get_PRIMASK();
	__disable_irq();
	if(status == 1) {
		dcdcTxData.txBuffer[0] = 0x81;
		dcdcTxData.txBuffer[1] = 0x8c;
		dcdcTxData.txBuffer[2] = 0x14;
	}
	if(status == 0) {
		dcdcTxData.txBuffer[0] = 0x80;
		dcdcTxData.txBuffer[1] = 0x8c;
		dcdcTxData.txBuffer[2] = 0x14;
	}
	__set_PRIMASK(primask);
}

void CAN_SetAirCompStatus(uint8_t status) {
	uint32_t primask = __get_PRIMASK();
	__disable_irq();
	if(status == 1) {
		airCompData.txBuffer[0] = 1600 / 20;
		airCompData.txBuffer[1] = 0x5a;
		airCompData.txBuffer[2] = (((uint8_t)(5 / 0.05)) >> 8);
		airCompData.airCompToggle = 1;
	}
	if(status == 0) {
		airCompData.txBuffer[0] = 0;
		airCompData.txBuffer[1] = 0;
		airCompData.txBuffer[2] = 0;
		airCompData.airCompToggle = 0;
	}
	__set_PRIMASK(primask);
}

void CAN_SetHeaterStatus(uint8_t status) {
	uint32_t primask = __get_PRIMASK();
	__disable_irq();
	if(status == 1) {
		heatingData.txBuffer[1] = (uint8_t) 1;
		heatingData.txBuffer[3] = 0x1e;
	}
	if(status == 0) {
		heatingData.txBuffer[1] = (uint8_t) 0;
		heatingData.txBuffer[3] = 0;
	}
	__set_PRIMASK(primask);
}

void CAN_SetRearBrakePressLimits(uint16_t min, uint16_t max) {
	uint32_t primask = __get_PRIMASK();
	__disable_irq();
	brakeData.min = min;
	brakeData.max = max;
	__set_PRIMASK(primask);
}

void CAN_SetSteeringStatus(uint8_t status) {
	uint32_t primask = __get_PRIMASK();
	__disable_irq();
	if(status == 1) {
		TxMessages.steering[0] = 3;
		TxMessages.steering[1] = (uint8_t) 1000;
		TxMessages.steering[2] = (uint8_t) (1000 >> 8);
		TxMessages.steering[3] = 0;
		TxMessages.steering[4] = 0;
		TxMessages.steering[5] = 0;
		TxMessages.steering[6] = 0;
		TxMessages.steering[7] = 0;
	}
	if(status == 0) {
		TxMessages.steering[0] = 0;
		TxMessages.steering[1] = 0;
		TxMessages.steering[2] = 0;
		TxMessages.steering[3] = 0;
		TxMessages.steering[4] = 0;
		TxMessages.steering[5] = 0;
		TxMessages.steering[6] = 0;
		TxMessages.steering[7] = 0;
	}
	__set_PRIMASK(primask);
}

bool CAN_GetSteeringData(SteeringData_t* out) {
    // 1. Check if we even have new data
    if(!appData.steeringUpdated) return false;

    // 2. CRITICAL SECTION: Disable IRQs to prevent "tearing"
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    // 3. Copy the data struct
    *out = (SteeringData_t)appData.steering; // Explicit cast to remove volatile warning
    appData.steeringUpdated = false;         // Reset flag

    // 4. Restore IRQs
    __set_PRIMASK(primask);
    return true;
}

void HAL_FDCAN_TxBufferCompleteCallback(FDCAN_HandleTypeDef *hfdcan, uint32_t BufferIndexes)
{
    HAL_GPIO_TogglePin(USR_LED_1_GPIO_Port, USR_LED_1_Pin); // TX complete event
}


void HAL_FDCAN_ErrorCallback(FDCAN_HandleTypeDef *hfdcan)
{
//	can_err = hfdcan->ErrorCode;
//	// printf("CAN bus error Call back!\r\n");
//	hfdcan->ErrorCode = HAL_FDCAN_ERROR_NONE;
}

/* USER CODE END 1 */
