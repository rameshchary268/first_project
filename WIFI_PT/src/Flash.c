/*
 * Flash.c
 *
 *  Created on: Dec 11, 2025
 *      Author: SaikrishnaKarutu
 */

#include "main.h"
#include "Flash.h"
#include "tx_api.h"
#include <string.h>

extern SPI_HandleTypeDef hspi2;
extern TX_TIMER file_timeout_timer;

uint16_t crc_usb   = CRC16_START_VALUE;
uint16_t crc_flash = CRC16_START_VALUE;
uint32_t total_len = 0;
uint32_t last_rx_time = 0;
uint8_t  file_in_progress = 0;
uint8_t  file_completed   = 0;
uint8_t UserRxBuffer[64];


uint32_t current_offset;
uint32_t current_sector;

void FLASH_CS_LOW(void)
{
	HAL_GPIO_WritePin(FLASH_CS_Port, FLASH_CS_Pin, GPIO_PIN_RESET);
}
void FLASH_CS_HIGH(void)
{
	HAL_GPIO_WritePin(FLASH_CS_Port, FLASH_CS_Pin, GPIO_PIN_SET);
}

uint8_t Flash_ReadStatus(void)
{
    uint8_t cmd = CMD_READ_STATUS1;
    uint8_t status = 0;

    FLASH_CS_LOW();
    HAL_SPI_Transmit(&hspi2, &cmd, 1, 100);
    HAL_SPI_Receive(&hspi2, &status, 1, 100);
    FLASH_CS_HIGH();

    return status;
}

void Flash_WriteStatus(uint8_t value)
{
    uint8_t cmd[2];
    cmd[0] = CMD_WRITE_STATUS1;
    cmd[1] = value;

    Flash_WriteEnable();

    FLASH_CS_LOW();
    HAL_SPI_Transmit(&hspi2, cmd, 2, 100);
    FLASH_CS_HIGH();

    Flash_WaitBusy();
}

void Flash_WriteEnable(void)
{
    uint8_t cmd = CMD_WRITE_ENABLE;

    FLASH_CS_LOW();
    HAL_SPI_Transmit(&hspi2, &cmd, 1, 100);
    FLASH_CS_HIGH();
}
void Flash_WriteDisable(void)
{
    uint8_t cmd = CMD_WRITE_DISABLE;

    FLASH_CS_LOW();
    HAL_SPI_Transmit(&hspi2, &cmd, 1, 100);
    FLASH_CS_HIGH();
}

void Flash_WaitBusy(void)
{
    while (Flash_ReadStatus() & 0x01); // BUSY = bit0
}

void Flash_Enter4ByteMode(void)
{
    uint8_t cmd = CMD_ENABLE_4BYTE;

    FLASH_CS_LOW();
    HAL_SPI_Transmit(&hspi2, &cmd, 1, 100);
//    HAL_SPI_Receive(&hspi2, buffer, size, HAL_MAX_DELAY);
    FLASH_CS_HIGH();


    read_config_reg();


}


void read_config_reg(void)
{

    uint8_t cmd = CMD_READ_CONFIG;
    uint8_t config_read[2];

    FLASH_CS_LOW();
    HAL_SPI_Transmit(&hspi2, &cmd, 1, 100);
    HAL_SPI_Receive(&hspi2, config_read, 2, HAL_MAX_DELAY);
    FLASH_CS_HIGH();

}
void Flash_Exit4ByteMode(void)
{
    uint8_t cmd = CMD_EXIT_4BYTE;

    FLASH_CS_LOW();
    HAL_SPI_Transmit(&hspi2, &cmd, 1, 100);
    FLASH_CS_HIGH();
    read_config_reg();


}

void Flash_sectorprog(uint32_t address, uint8_t *data, uint16_t size)
{
    uint8_t cmd[5];
    address = address*4095;
    Flash_WriteEnable();

    cmd[0] = CMD_PAGE_PROGRAM_4B;
    cmd[1] = (address >> 24) & 0xFF;
    cmd[2] = (address >> 16) & 0xFF;
    cmd[3] = (address >>  8) & 0xFF;
    cmd[4] = (address >>  0) & 0xFF;

    FLASH_CS_LOW();
    HAL_SPI_Transmit(&hspi2, cmd, 5, 100);
    HAL_SPI_Transmit(&hspi2, data, size, 100);
    FLASH_CS_HIGH();

    Flash_WaitBusy();
}

//void Flash_Write(uint32_t address, uint8_t *data, uint16_t size)
//{
//    uint8_t cmd[5];
//
//    Flash_WriteEnable();
//
//    cmd[0] = CMD_PAGE_PROGRAM;
//    cmd[1] = (address >> 24) & 0xFF;
//    cmd[2] = (address >> 16) & 0xFF;
//    cmd[3] = (address >>  8) & 0xFF;
//    cmd[4] = (address >>  0) & 0xFF;
//
//    FLASH_CS_LOW();
//    HAL_SPI_Transmit(&hspi2, cmd, 4, 100);
//    HAL_SPI_Transmit(&hspi2, data, size, 100);
//    FLASH_CS_HIGH();
//
//    Flash_WaitBusy();
//}

void Flash_Read(uint32_t address, uint8_t *buffer, uint16_t size)
{
    uint8_t cmd[5];
    address = address*4095;
    cmd[0] = CMD_READ_DATA;
    cmd[1] = (address >> 24) & 0xFF;
    cmd[2] = (address >> 16) & 0xFF;
    cmd[3] = (address >>  8) & 0xFF;
    cmd[4] = (address >>  0) & 0xFF;

    FLASH_CS_LOW();
    HAL_SPI_Transmit(&hspi2, cmd, 5, HAL_MAX_DELAY);
    HAL_SPI_Receive(&hspi2, buffer, size, HAL_MAX_DELAY);
    FLASH_CS_HIGH();
}

void Fullchip_erase()
{
	uint8_t cmd = CMD_CHIP_ERASE;
	  Flash_WriteEnable();
	  FLASH_CS_LOW();
	    HAL_SPI_Transmit(&hspi2, &cmd, 1, 100);
	    FLASH_CS_HIGH();

}



void Flash_EraseSector(uint32_t sector)
{
    uint8_t cmd[5];

    Flash_WriteEnable();
    sector = sector *FLASH_SECTOR_SIZE;
    cmd[0] = CMD_SECTOR_ERASE_4B;
    cmd[1] = (sector >> 24) & 0xFF;
    cmd[2] = (sector >> 16) & 0xFF;
    cmd[3] = (sector >> 8)  & 0xFF;
    cmd[4] = (sector & 0xFF);

    FLASH_CS_LOW();
    HAL_SPI_Transmit(&hspi2, cmd, 5, 100);
    FLASH_CS_HIGH();

    Flash_WaitBusy();
}

void Flash_EraseBlock64K(uint32_t address)
{
    uint8_t cmd[5];
    address = address*4095;
    Flash_WriteEnable();

    cmd[0] = CMD_BLOCK_ERASE_64K;
    cmd[1] = (address >> 24) & 0xFF;
    cmd[2] = (address >> 16) & 0xFF;
    cmd[3] = (address >> 8)  & 0xFF;
    cmd[4] = address & 0xFF;

    FLASH_CS_LOW();
    HAL_SPI_Transmit(&hspi2, cmd, 5, 100);
    FLASH_CS_HIGH();

    Flash_WaitBusy();
}
#define FLASH_SECTOR_SIZE  4096
#define FLASH_PAGE_SIZE    256

void Flash_WriteBuffer(uint32_t sector,
                       uint16_t offset,
                       uint8_t *data,
                       uint32_t length)
{
    uint32_t address = sector * FLASH_SECTOR_SIZE + offset;
    uint32_t remaining = length;
    uint32_t chunk;

    while (remaining > 0)
    {
        // stay inside page
        chunk = FLASH_PAGE_SIZE - (address % FLASH_PAGE_SIZE);
        if (chunk > remaining)
            chunk = remaining;

        Flash_WriteEnable();

        uint8_t cmd[5];
        cmd[0] = CMD_PAGE_PROGRAM_4B;
        cmd[1] = (address >> 24) & 0xFF;
        cmd[2] = (address >> 16) & 0xFF;
        cmd[3] = (address >> 8)  & 0xFF;
        cmd[4] = address & 0xFF;

        FLASH_CS_LOW();
        HAL_SPI_Transmit(&hspi2, cmd, 5, 100);
        HAL_SPI_Transmit(&hspi2, data, chunk, 100);
        FLASH_CS_HIGH();

        Flash_WaitBusy();

        address   += chunk;
        data      += chunk;
        remaining -= chunk;
    }
}


void Flash_ReadBuffer(uint32_t sector,
                      uint16_t offset,
                      uint8_t *data,
                      uint32_t length)
{
    uint32_t address = sector * FLASH_SECTOR_SIZE + offset;

    uint8_t cmd[5];
    cmd[0] = CMD_READ_DATA;   // 0x13 (4-byte read)
    cmd[1] = (address >> 24) & 0xFF;
    cmd[2] = (address >> 16) & 0xFF;
    cmd[3] = (address >> 8)  & 0xFF;
    cmd[4] = address & 0xFF;

    FLASH_CS_LOW();
    HAL_SPI_Transmit(&hspi2, cmd, 5, 100);
    HAL_SPI_Receive(&hspi2, data, length, 100);
    FLASH_CS_HIGH();
}

uint32_t Flash_CountValidData(uint8_t *buf, uint32_t max_len)
{
    uint32_t i;
    for (i = 0; i < max_len; i++)
    {
        if (buf[i] == 0xFF)
            break;
    }
    return i;
}

void USB_FLASH_upload(   ULONG *rx_actual_length)
{

	crc_usb = CRC16_START_VALUE;
	    total_len = 0;
	    current_sector = CONFIG_START_SECTOR;
	    current_offset = 0;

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
