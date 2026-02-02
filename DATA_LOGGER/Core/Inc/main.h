/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32u5xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);
void MX_USB_OTG_FS_PCD_Init(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define MAIN_MON_Pin GPIO_PIN_0
#define MAIN_MON_GPIO_Port GPIOC
#define DCD_Pin GPIO_PIN_4
#define DCD_GPIO_Port GPIOA
#define UART3_RX_GSM_Pin GPIO_PIN_5
#define UART3_RX_GSM_GPIO_Port GPIOA
#define UART3_CTS_GSM_Pin GPIO_PIN_6
#define UART3_CTS_GSM_GPIO_Port GPIOA
#define UART3_TX_GSM_Pin GPIO_PIN_7
#define UART3_TX_GSM_GPIO_Port GPIOA
#define RI_Pin GPIO_PIN_4
#define RI_GPIO_Port GPIOC
#define DTR_Pin GPIO_PIN_5
#define DTR_GPIO_Port GPIOC
#define ON_OFF_MCU_Pin GPIO_PIN_0
#define ON_OFF_MCU_GPIO_Port GPIOB
#define UART3_RTS_GSM_Pin GPIO_PIN_1
#define UART3_RTS_GSM_GPIO_Port GPIOB
#define RESET_MCU_Pin GPIO_PIN_2
#define RESET_MCU_GPIO_Port GPIOB
#define WAKEUP_MCU_Pin GPIO_PIN_7
#define WAKEUP_MCU_GPIO_Port GPIOE
#define LED_STS2_Pin GPIO_PIN_9
#define LED_STS2_GPIO_Port GPIOC
#define LED_STS1_Pin GPIO_PIN_8
#define LED_STS1_GPIO_Port GPIOA
#define USB_DETECT_Pin GPIO_PIN_10
#define USB_DETECT_GPIO_Port GPIOA
#define UART1_RTS_WIFI_Pin GPIO_PIN_3
#define UART1_RTS_WIFI_GPIO_Port GPIOB
#define UART1_CTS_WIFI_Pin GPIO_PIN_4
#define UART1_CTS_WIFI_GPIO_Port GPIOB
#define UART1_TX_WIFI_Pin GPIO_PIN_6
#define UART1_TX_WIFI_GPIO_Port GPIOB
#define UART1_RX_WIFI_Pin GPIO_PIN_7
#define UART1_RX_WIFI_GPIO_Port GPIOB
#define I2C_SCL_EEPROM_Pin GPIO_PIN_8
#define I2C_SCL_EEPROM_GPIO_Port GPIOB
#define I2C_SDA_EEPROM_Pin GPIO_PIN_9
#define I2C_SDA_EEPROM_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
