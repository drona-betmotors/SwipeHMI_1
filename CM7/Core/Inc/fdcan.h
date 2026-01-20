/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    fdcan.h
  * @brief   This file contains all the function prototypes for
  *          the fdcan.c file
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
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __FDCAN_H__
#define __FDCAN_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "string.h"

/* USER CODE BEGIN Includes */
#include <stdbool.h>
#include "betDbc.h"
/* USER CODE END Includes */

extern FDCAN_HandleTypeDef hfdcan1;

extern FDCAN_HandleTypeDef hfdcan2;

/* USER CODE BEGIN Private defines */

/* we are using extended IDs (29-bit identifiers) */

/* THESE (EXTENDED IDs!) MESSAGES ARE RECEIVED OVER CAN! */
	   	   /* CAN MESSAGE */	/* CAN ID */
#define 	STEERING_RX			0x0CFFBE64
#define		AIRCOMP_RX			0x18FFFD94
#define		PROC_DATA_1_TX		0x0CFFBD64
// MSG_MASK is bit-wise OR of all messages that we want to transmit
#define		RX_CAN_MSG_MASK			STEERING_RX | AIRCOMP_RX | PROC_DATA_1_TX

/* THESE (EXTENDED IDs!) MESSAGE ARE SENT OVER CAN! */
   	   	   /* CAN MESSAGE */	/* CAN ID */
#define 	STEERING_ENABLE		0x0CFFBB01
#define		STEERING_SETPOINT	0x0CFFBB01
#define		AIRCOMP_TX			0x0CFFFC30
// MSG_MASK is bit-wise OR of all messages that we want to transmit
#define		TX_CAN_MSG_MASK			STEERING_ENABLE | STEERING_SETPOINT | AIRCOMP_TX

/* THESE (STANDARD IDs!) MESSAGE ARE RECEIVED OVER CAN! */
		/* CAN MESSAGE */			/* CAN ID */
#define		HEATING_RX					0x18
#define		AIRCOMP_RX_PRESS_BRAKE_REAR 0x300
#define		DCDC_RX						0x26A
#define 	RX_STD_CAN_MSG_MASK		HEATING_RX

/* THESE (EXTENDED IDs!) MESSAGE ARE SENT OVER CAN! */
		/* CAN MESSAGE */	/* CAN ID */
#define		HEATING_TX			0x63
#define		DCDC_TX				0x260
#define		TX_STD_CAN_MSG_MASK		HEATING_TX

/* USER CODE END Private defines */

void MX_FDCAN1_Init(void);
void MX_FDCAN2_Init(void);

/* USER CODE BEGIN Prototypes */
void FDCAN_TxFrame(uint8_t *txd, uint32_t fid, bool extended, uint32_t dlc);
void CANValue_SetFromISR(uint32_t v);

typedef struct {
    uint16_t flowRate;          // Bits 16-31
    uint16_t pressureHighSide;  // Bits 32-47
    uint16_t pressureLowSide;   // Bits 48-63
} SteeringData_t;

typedef struct {
	uint8_t txBuffer[8]; // heaterEnable and targetCoolantTemp is combined in this buffer. The start bits are different
	uint8_t status;
	int8_t coolantOutTemp;
	uint8_t actualCurrent;
} HeatingData_t;

typedef struct {
	uint8_t txBuffer[8];
	uint8_t airCompTractVolt;
	uint8_t airCompTorque;
	uint8_t airCompPower;
	uint8_t hysterisis;
	uint8_t airCompToggle;
} AirCompData_t;

typedef struct {
    uint16_t rearPressure;    // Start Bit 0, Length 16 (Unsigned)
    uint16_t min;
	uint16_t max;
} Brake_Rx_t;

typedef struct {
    uint16_t lvCurrent;   // Start Bit 48, Length 16, Big Endian
    uint8_t  lvVoltage;   // Start Bit 16, Length 8
} DCDC_Rx_t;

typedef struct {
	uint8_t txBuffer[3];
    uint8_t runCommand;   // Start Bit 0 (1 bit, 0 or 1)
    uint8_t lvCommand;    // Start Bit 8 (8 bits, 0-255)
} DCDC_Tx_t;

typedef struct {
	uint8_t steering[8];
	HeatingData_t heatingData;
	AirCompData_t airCompData;
	DCDC_Tx_t	dcdcData;
} TxMessage_t;

bool CAN_GetSteeringData(SteeringData_t* out);
bool CAN_GetHeatingData(HeatingData_t* out);
bool CAN_GetAirCompData(AirCompData_t *out);
bool CAN_GetBrakeData(Brake_Rx_t* out);
bool CAN_GetDCDCData(DCDC_Rx_t* out);

void CAN_SetDCDCStatus(uint8_t status);
void CAN_SetAirCompStatus(uint8_t status);
void CAN_SetHeaterStatus(uint8_t status);
void CAN_SetSteeringStatus(uint8_t status);
void CAN_SetRearBrakePressLimits(uint16_t, uint16_t);

static TxMessage_t TxMessages;

void CanTx(void *arg);
void CanRecv(void *argument);
void Hysterisis(void *arg);

void updateTxBuffers(uint8_t *buffer, uint32_t id);

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __FDCAN_H__ */
