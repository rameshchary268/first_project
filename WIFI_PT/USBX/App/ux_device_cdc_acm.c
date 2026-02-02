/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    ux_device_cdc_acm.c
  * @author  MCD Application Team
  * @brief   USBX Device applicative file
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
#include "ux_device_cdc_acm.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdint.h"
#include <Flash.h>
#include "Crc.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */



uint8_t rx_buf[1024];
extern uint32_t total_len ;
extern uint16_t crc_usb;
extern uint8_t UserRxBuffer[64];

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
extern TX_EVENT_FLAGS_GROUP event_flags;
extern TX_QUEUE flash_queue;


UX_SLAVE_CLASS_CDC_ACM *cdc_acm;
uint32_t total_bytes=0;
flash_packet_t pkt;
//

extern uint8_t  file_in_progress;
extern TX_TIMER file_timeout_timer;
extern uint8_t  file_completed;
extern uint32_t current_offset;
extern uint32_t current_sector;
extern uint32_t last_rx_time;





flash_cb_t flash_cb;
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

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void CB_init(flash_cb_t *cb)
{
	cb->write_sector = 4096;
	cb->write_offset = 0;
	cb->read_sector = 4096;
	cb->read_offset = 0;

	cb->used_bytes = 0;
	cb->state = FLASH_EMPTY;




}
static void advance_read_pointer(flash_cb_t *cb,uint32_t size)
{
	cb->read_offset += size;
	while(cb->read_offset >= FLASH_SECTOR_SIZE)
	{
		cb->read_offset -= FLASH_SECTOR_SIZE;
		cb->read_sector++;
		if(cb->read_sector >= FLASH_SECTOR_END)
		{
			cb->read_sector = FLASH_SECTOR_START;
		}
	}
}

static void advance_write_pointer(flash_cb_t *cb,uint32_t size)
{
	cb->write_offset += size;
	while(cb->write_offset >= FLASH_SECTOR_SIZE)
	{
		cb->write_offset -= FLASH_SECTOR_SIZE;
		cb->write_sector++;
		if(cb->write_sector >= FLASH_SECTOR_END)
		{
			cb->write_sector = FLASH_SECTOR_START;
		}
	}
}

uint8_t readbuf[32] = {0};
void Flash_Rewrite_Test(void)
{
    uint8_t write1[] = "HELLO_FLASH";
    uint8_t write2[] = "NEW_DATA_OK";


    uint32_t sector = 0;
    uint16_t offset = 0;

    /* -------- First write -------- */
    Flash_EraseSector(sector);

    Flash_WriteBuffer(sector, offset, write1, sizeof(write1));
    Flash_ReadBuffer(sector, offset, readbuf, sizeof(write1));

    // breakpoint here → readbuf should be "HELLO_FLASH"

    /* -------- Rewrite -------- */
    memset(readbuf, 0, sizeof(readbuf));

//    Flash_EraseSector(sector);   // MUST erase again

    Flash_WriteBuffer(sector, offset, write2, sizeof(write2));
    Flash_ReadBuffer(sector, offset, readbuf, sizeof(write2));

    // breakpoint here → readbuf should be "NEW_DATA_OK"
}


/* USER CODE END 0 */

/**
  * @brief  USBD_CDC_ACM_Activate
  *         This function is called when insertion of a CDC ACM device.
  * @param  cdc_acm_instance: Pointer to the cdc acm class instance.
  * @retval none
  */
VOID USBD_CDC_ACM_Activate(VOID *cdc_acm_instance)
{
  /* USER CODE BEGIN USBD_CDC_ACM_Activate */
	cdc_acm = (UX_SLAVE_CLASS_CDC_ACM *)cdc_acm_instance;
//UX_PARAMETER_NOT_USED(cdc_acm_instance);
  /* USER CODE END USBD_CDC_ACM_Activate */

  return;
}

/**
  * @brief  USBD_CDC_ACM_Deactivate
  *         This function is called when extraction of a CDC ACM device.
  * @param  cdc_acm_instance: Pointer to the cdc acm class instance.
  * @retval none
  */
VOID USBD_CDC_ACM_Deactivate(VOID *cdc_acm_instance)
{
  /* USER CODE BEGIN USBD_CDC_ACM_Deactivate */
  UX_PARAMETER_NOT_USED(cdc_acm_instance);
  /* USER CODE END USBD_CDC_ACM_Deactivate */

  return;
}

/**
  * @brief  USBD_CDC_ACM_ParameterChange
  *         This function is invoked to manage the CDC ACM class requests.
  * @param  cdc_acm_instance: Pointer to the cdc acm class instance.
  * @retval none
  */
VOID USBD_CDC_ACM_ParameterChange(VOID *cdc_acm_instance)
{
  /* USER CODE BEGIN USBD_CDC_ACM_ParameterChange */
  UX_PARAMETER_NOT_USED(cdc_acm_instance);
  /* USER CODE END USBD_CDC_ACM_ParameterChange */

  return;
}

/* USER CODE BEGIN 1 */
VOID usbx_cdc_acm_write_thread_entry(ULONG thread_input)
{
      /* Private Variables */
      ULONG tx_actual_length;
      const uint8_t message[] = "USBX Application Running!\r\n";
      while(1)
      {
    	  if(cdc_acm != UX_NULL)
    	      	  {
    	               ux_device_class_cdc_acm_write(cdc_acm, (UCHAR *)(message), sizeof(message), &tx_actual_length);
    	      	  }
//             ux_device_class_cdc_acm_write(cdc_acm, (UCHAR *)(message), sizeof(message), &tx_actual_length);
             tx_thread_sleep(100);
      }
}


void Flash_Verify_CRC(void)
{
    uint32_t remaining = total_len;
    uint32_t sector = CONFIG_START_SECTOR;
    uint16_t offset = 0;
    uint32_t read_len;

    uint16_t crc_flash = CRC16_START_VALUE;
    uint8_t  read_buf[USB_PACKET_SIZE];

    while (remaining > 0)
    {
        /* Decide how much to read */
        read_len = (remaining > USB_PACKET_SIZE) ?
                    USB_PACKET_SIZE : remaining;

        /* Read from flash */
        Flash_ReadBuffer(sector,
                         offset,
                         read_buf,
                         read_len);

        /* Update CRC */
        crc_flash = crc16_ccitt_bin(read_buf,
                                    read_len,
                                    crc_flash);

        /* Update pointers */
        offset += read_len;
        if (offset >= FLASH_SECTOR_SIZE)
        {
            sector++;
            offset = 0;
        }

        remaining -= read_len;
    }

    /* Compare CRCs */
    if (crc_flash == crc_usb)
    {
    	// when write and read from flash is ok then the event_flag is set
        tx_event_flags_set(&event_flags,
                           FLASH_CRC_OK_FLAG,
                           TX_OR);
    }
}
uint16_t Flash_Calculate_CRC(uint32_t start_sector,
                             uint32_t total_len)
{
    uint16_t crc = CRC16_START_VALUE;
    uint8_t buf[512];

    uint32_t sector = start_sector;
    uint32_t offset = 0;
    uint32_t remaining = total_len;

    while (remaining)
    {
        uint32_t chunk = (remaining > sizeof(buf)) ?
                          sizeof(buf) : remaining;

        Flash_ReadBuffer(sector, offset, buf, chunk);

        crc = crc16_ccitt_bin(buf, chunk, crc);

        offset += chunk;
        if (offset >= FLASH_SECTOR_SIZE)
        {
            sector++;
            offset = 0;
        }

        remaining -= chunk;
    }

    return crc;
}

int Flash_CB_Read(flash_cb_t *cb, uint8_t *data, uint16_t len)
{
	if(cb->used_bytes == 0)
	{
		cb->state = FLASH_EMPTY;
		return -1;

	}

	cb->state = FLASH_READING;

	Flash_ReadBuffer(cb->write_sector, cb->write_offset, data, len);
	advance_read_pointer(cb, len);
	 cb->used_bytes -= len;

		    if (cb->used_bytes == FLASH_TOTAL_SIZE)
		    {
		    	  cb->state = FLASH_FULL;

		    }

		    return 0;

}


int Flash_CB_Write(flash_cb_t *cb, uint8_t *data, uint16_t len)
{
//	if(cb->used_bytes == 0)
//	{
//		cb->state = FLASH_EMPTY;
//		return -1;
//	}
	if(cb->used_bytes+len > FLASH_TOTAL_SIZE)
	{
		cb->state = FLASH_FULL;
		return -1;
	}
	cb->state = FLASH_WRITING;

	Flash_WriteBuffer(cb->write_sector, cb->write_offset, data, len);
	advance_write_pointer(cb, len);

	 cb->used_bytes += len;

	    if (cb->used_bytes == FLASH_TOTAL_SIZE)
	    {
	    	  cb->state = FLASH_FULL;

	    }


	    return 0;


}

VOID usbx_cdc_acm_read_thread_entry(ULONG thread_input)
{
    ULONG rx_actual_length;
    UINT status;

    Flash_Enter4ByteMode();
    Flash_WriteStatus(0x00);


    while (1)
    {
        if (cdc_acm != UX_NULL)
        {
            status = ux_device_class_cdc_acm_read(
                        cdc_acm,
                        (UCHAR *)UserRxBuffer,
                        USB_PACKET_SIZE,
                        &rx_actual_length);



            // below is the data that will be sent to the FLASH in Circular buffer"
//            if (status == UX_SUCCESS && rx_actual_length > 0)
//            {
//            	Flash_CB_Write(&flash_cb, UserRxBuffer, rx_actual_length);
//
//            }


            // below is the program for files to flash in SPI


            if (status == UX_SUCCESS && rx_actual_length > 0)
                  {
                      /* 1️ Calculate CRC on USB data */
                      crc_usb = crc16_ccitt_bin(UserRxBuffer,
                                                rx_actual_length,
                                                crc_usb);

                      file_in_progress = 1;
                      file_completed = 0;
                      last_rx_time = HAL_GetTick();

                      /* 2️ Erase sector once */
                      if (current_offset == 0)
                      {
                          Flash_EraseSector(current_sector);
                      }

                      /* 3️⃣ Write to flash */
                      Flash_WriteBuffer(current_sector,
                                        current_offset,
                                        UserRxBuffer,
                                        rx_actual_length);

                      total_len += rx_actual_length;

                      /* 4️ Update offset & sector */
                      current_offset += rx_actual_length;
                      if (current_offset >= FLASH_SECTOR_SIZE)
                      {
                          current_sector++;
                          current_offset = 0;
                      }
                      tx_timer_deactivate(&file_timeout_timer);
                        tx_timer_activate(&file_timeout_timer);
                  }

        }

        tx_thread_sleep(10);
    }
}

///* Private Variables */
//			  ULONG rx_actual_length;
//		uint32_t i =0;
//		uint32_t sectorpage=0;
//		uint8_t inc_val=0;
//		flash_packet_t pkt;
//
//
//	  /* Infinite Loop */
//	  while(1)
//	  {
//			 if(cdc_acm != UX_NULL)
//			 {
//				   ux_device_class_cdc_acm_read(cdc_acm, (UCHAR *)UserRxBuffer, 5, &rx_actual_length);
//
//				   if (rx_actual_length > 0)
//							 {
//								 pkt.length = rx_actual_length;
//
//								 tx_queue_send(&flash_queue, &pkt, TX_WAIT_FOREVER);
//							 }
//					if(inc_val==0)
//					{
//						Flash_EraseSector(i);
//					}
//					else if(inc_val == 4){
//						inc_val =0;
//					}
//					Flash_sectorprog(sectorpage,(uint8_t*)UserRxBuffer, 1024);
//
//					 inc_val++;
//
//			 }
//			 tx_thread_sleep(1);
//	  }
//}
//



/* USER CODE END 1 */
