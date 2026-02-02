/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_threadx.c
  * @author  MCD Application Team
  * @brief   ThreadX applicative file
  ******************************************************************************
    * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include <stdint.h>
#include "BLE.h"
#include "WIFI.h"
#include "Delay.h"
#include <Flash.h>
#include "stdio.h"

extern uint8_t   wifi_rx_bfr[7*WIFI_MTU];
extern UART_INFO  uart1_info;
extern UART_HandleTypeDef huart1;
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
uint8_t write_data1[25] = "Hello sai krishna";
uint8_t write_data2[25] = "krishna krishna krishna";
uint8_t read_data[25];
uint8_t tx_buf[1024];
uint8_t rx_buf1[1024];

extern uint16_t crc_usb;
 uint16_t crc_flash;
//
 extern uint32_t total_len;
extern TIM_HandleTypeDef htim2;
 uint8_t  file_in_progress;
 uint8_t  file_completed;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define THREAD_STACK_SIZE 1024*10

#define FILE_TIMEOUT_MS 2000
#define FILE_TIMEOUT_TICKS (FILE_TIMEOUT_MS * TX_TIMER_TICKS_PER_SECOND / 1000)

TX_TIMER file_timeout_timer;

//volatile uint32_t total_bytes = 0;
//volatile uint8_t  file_in_progress = 0;
//volatile uint8_t  file_completed = 0;


static TX_THREAD WIFI_thread;

static TX_THREAD SPI_flash;
static TX_THREAD File_Process;

uint8_t WIFI_stack[THREAD_STACK_SIZE];
uint8_t SPI_flash_stack[THREAD_STACK_SIZE];
uint8_t File_Process_stack[THREAD_STACK_SIZE];

TX_EVENT_FLAGS_GROUP event_flags;
TX_QUEUE flash_queue;
flash_packet_t flash_queue_buffer[FLASH_QUEUE_DEPTH];

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
extern TIM_HandleTypeDef htim6;
extern TX_EVENT_FLAGS_GROUP event_flags;
ULONG actual_flags;
VOID WIFI_thread_entry(ULONG arg);
VOID MAX_RTD_entry(ULONG arg);
extern flash_packet_t pkt;
//VOID BLE_thread_entry(ULONG arg);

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

  /* USER CODE END App_ThreadX_MEM_POOL */
  /* USER CODE BEGIN App_ThreadX_Init */

   tx_thread_create(&WIFI_thread,"WIFI thread",WIFI_thread_entry,0x1234,WIFI_stack,THREAD_STACK_SIZE,15,15,1,TX_AUTO_START);

//   tx_thread_create(&BLE_thread,"BLE thread",BLE_thread_entry,0x124,BLE_stack,THREAD_STACK_SIZE,20,20,1,TX_AUTO_START);
  tx_thread_create(&File_Process,"File Process thread",File_Process_Thread_entry,0x124,File_Process_stack,THREAD_STACK_SIZE,20,20,1,TX_AUTO_START);


   tx_thread_create(&SPI_flash,"SPI_flash thread",SPI_flash_thread_entry,0x1234,SPI_flash_stack,THREAD_STACK_SIZE,15,15,1,TX_AUTO_START);

   tx_event_flags_create(&event_flags, "MyEventFlags");

   tx_queue_create(&flash_queue,
                   "Flash Queue",
                   sizeof(flash_packet_t) / sizeof(ULONG),
                   flash_queue_buffer,
                   sizeof(flash_queue_buffer));

   tx_timer_create(&file_timeout_timer,
                   "File Timeout Timer",
                   File_Timeout_Timer_Callback,
                   0,
                   FILE_TIMEOUT_TICKS,
                   0,              // one-shot timer
                   TX_NO_ACTIVATE);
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
	if (HAL_TIM_RegisterCallback(&htim2, HAL_TIM_PERIOD_ELAPSED_CB_ID, TimeBase_Gen) == HAL_OK)
		 {
		   // Successfully added the call-back function
			HAL_TIM_Base_Start_IT(&htim2);        // Start Timer3
		   HAL_NVIC_EnableIRQ(TIM2_IRQn);        // Enable Timer3 interrupt
		 }

  /* USER CODE END Before_Kernel_Start */

  tx_kernel_enter();

  /* USER CODE BEGIN Kernel_Start_Error */

  /* USER CODE END Kernel_Start_Error */
}

/* USER CODE BEGIN 1 */
VOID WIFI_thread_entry(ULONG arg)
{
	char *pt = "AT+CPWROFF\r\n";

	while(1)
	{
		WIFI_Process();
//		HAL_UART_Transmit_IT(&huart1,&pt[0],strlen(pt));
////		tx_thread_sleep(500);
//		HAL_UARTEx_ReceiveToIdle_IT(&huart1, &wifi_rx_bfr[0], uart1_info.rx_size);
//
		tx_thread_sleep(1);
	    //BLE_Process();
	}
}


VOID SPI_flash_thread_entry(ULONG arg)
{

	    while (1)
	    {
			tx_event_flags_get(&event_flags,          // which group
											0x02,                  // which bit(s) we want
											TX_OR_CLEAR,          // TX_OR_CLEAR ? wait for any, then clear them
											&actual_flags,         // result
											TX_WAIT_FOREVER);      // how long to wait


	        crc_flash = Flash_Calculate_CRC(CONFIG_START_ADDR,
	                                        total_len);

	        if (crc_usb == crc_flash)
	        {
	            printf("FLASH VERIFY OK\n");
	        }
	        else
	        {
	            printf("FLASH VERIFY FAIL\n");
	        }
	    }

//	    uint32_t sector = 10;
//	    uint32_t offset = 0;
//		  Flash_Enter4ByteMode();
//		       Flash_WriteStatus(0x00);  // Protection Disable
//		       // tx_queue_receive(&flash_queue, &pkt, TX_WAIT_FOREVER);
//
//	    while (1)
//	    {
//			tx_event_flags_get(&event_flags,          // which group
//											0x02,                  // which bit(s) we want
//											TX_OR_CLEAR,          // TX_OR_CLEAR ? wait for any, then clear them
//											&actual_flags,         // result
//											TX_WAIT_FOREVER);      // how long to wait
//
//	        /* Erase once per sector (4 KB) */
//	        if (offset == 0)
//	        {
//	            Flash_EraseSector(sector);
//	        }
//	        Flash_WriteBuffer(sector, offset, pkt.data, pkt.length);
//
//	        Flash_ReadBuffer(sector, offset, rx_buf1, pkt.length );
//
//	        offset += pkt.length;
//
//	        /* Move to next sector after 4 KB */
//	        if (offset >= FLASH_SECTOR_SIZE)
//	        {
//	            sector++;
//	            offset = 0;
//	        }
//	        tx_thread_sleep(10);
//	    }



	// Fill test pattern
//	for (int i = 0; i < 10; i++)
//	    tx_buf[i] = i & 0xFF;
//
//	  Flash_Enter4ByteMode();
//	       Flash_WriteStatus(0x00);  // Protection Disable
//	       Fullchip_erase();



////	        Flash_EraseSector(1);  //Erase Sector
//	       Flash_EraseSector(15);
//	       Flash_sectorprog(15, write_data1, 25);
//	       Flash_Read(15, read_data, 25);
//	       Flash_EraseSector(15);
//	       Flash_sectorprog(15, write_data2, 25);
//	       Flash_Read(15, read_data, 25);
////	        Flash_sectorprog(1, write_data, 25);
////	         Read back
//
//	        Flash_Read(1, read_data, 25);

//	        1. Erase
	       //Flash_EraseSector(5);

	       // 2. Write 1 KB
	      // Flash_WriteBuffer(5, 100, tx_buf, 10);
//
//	       // 3. Read back
	      // Flash_ReadBuffer(5, 100, rx_buf1,10);
//
//	       // 4. Count valid data
	      // uint32_t valid = Flash_CountValidData(rx_buf1, 1024);
//
//
//	        while(1)
//			{
//
//			}
}

void File_Process_Thread_entry(ULONG arg)
{
    while (1)
    {
        if (file_completed)
        {
            file_completed = 0;

            Flash_Verify_CRC();
            total_len = 0;
        }

        tx_thread_sleep(10);
    }
}
void File_Timeout_Timer_Callback(ULONG arg)
{
    if (file_in_progress && !file_completed)
    {
        file_completed = 1;
        file_in_progress = 0;
    }
}
/* USER CODE END 1 */
