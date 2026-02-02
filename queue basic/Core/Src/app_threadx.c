/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_threadx.c
  * @author  MCD Application Team
  * @brief   ThreadX applicative file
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

/* Includes ------------------------------------------------------------------*/
#include "app_threadx.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
TX_THREAD File_Process;
TX_THREAD Flash_Write;

TX_QUEUE  file_queue;

/* Stack sizes */

#define THREAD_STACK_SIZE    1024

/* Queue settings */
#define QUEUE_LENGTH         8

/* Queue storage area */
ULONG file_queue_buffer[QUEUE_LENGTH];
/* Stack memory */
ULONG File_Process_stack[THREAD_STACK_SIZE / sizeof(ULONG)];
ULONG Flash_Write_stack[THREAD_STACK_SIZE / sizeof(ULONG)];
/* USER CODE END Includes */


/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/**
  * @brief  Application ThreadX Initialization.
  * @param memory_ptr: memory pointer
  * @retval int
  */
UINT App_ThreadX_Init(VOID *memory_ptr)
{
  UINT ret = TX_SUCCESS;
  /* USER CODE BEGIN App_ThreadX_MEM_POOL */
  /* Create Queue */
  /* Create Queue */
      tx_queue_create(&file_queue,
                      "File Queue",
                      TX_1_ULONG,
                      file_queue_buffer,
                      sizeof(file_queue_buffer));

      /* Create File Process Thread */
      tx_thread_create(&File_Process,
                       "File Process thread",
                       File_Process_Thread_entry,
                       0x124,
                       File_Process_stack,
                       THREAD_STACK_SIZE,
                       20,
                       20,
                       1,
                       TX_AUTO_START);

      /* Create Flash Write Thread */
      tx_thread_create(&Flash_Write,
                       "Flash Write thread",
                       Flash_Write_Thread_entry,
                       0x125,
                       Flash_Write_stack,
                       THREAD_STACK_SIZE,
                       21,
                       21,
                       1,
                       TX_AUTO_START);
  /* USER CODE END App_ThreadX_MEM_POOL */
  /* USER CODE BEGIN App_ThreadX_Init */
  /* USER CODE END App_ThreadX_Init */

  return ret;
}

  /**
  * @brief  Function that implements the kernel's initialization.
  * @param  None
  * @retval None
  */
void MX_ThreadX_Init(void)
{
  /* USER CODE BEGIN Before_Kernel_Start */

  /* USER CODE END Before_Kernel_Start */

  tx_kernel_enter();

  /* USER CODE BEGIN Kernel_Start_Error */

  /* USER CODE END Kernel_Start_Error */
}

/* USER CODE BEGIN 1 */
VOID File_Process_Thread_entry(ULONG thread_input)
{
    ULONG data = 0;
UINT status;

    while (1)
    {
        data++;

//        status = tx_queue_send(&file_queue, &data, TX_WAIT_FOREVER);

        printf("File_Process sent: %lu\n", data);

        tx_thread_sleep(TX_TIMER_TICKS_PER_SECOND);
    }
}

VOID Flash_Write_Thread_entry(ULONG thread_input)
{
    ULONG received_data;
    UINT status;
    while (1)
    {
       status =  tx_queue_receive(&file_queue, &received_data, TX_WAIT_FOREVER);

        printf("Flash_Write received: %lu\n", received_data);
    }
}


/* USER CODE END 1 */
