/*
 * Flash.h
 *
 *  Created on: Dec 11, 2025
 *      Author: SaikrishnaKarutu
 */

#ifndef FLASH_H_
#define FLASH_H_

#ifndef MX25L25645_H
#define MX25L25645_H

#include "stm32u5xx_hal.h"
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <tx_port.h>

#define FLASH_SPI_HANDLE     hspi2

#define FLASH_CS_Port   GPIOB
#define FLASH_CS_Pin         GPIO_PIN_12

#define USE_4BYTE_ADDR       1

#define PAGE_SIZE            256

#define FLASH_SECTOR_SIZE    4096
#define FLASH_64K_BLOCK_SIZE (64 * 1024)

// **************************1st 16MB ***************************************
/* SPI Flash size info */
#define SPI_FLASH_TOTAL_SIZE        (32 * 1024 * 1024)
#define SPI_FLASH_USED_SIZE         (16 * 1024 * 1024)

/* Base address */
#define SPI_FLASH_BASE_ADDR         0x00000000

/* Configuration (128 KB) */
#define CONFIG_START_ADDR           0x00000000
#define CONFIG_START_SECTOR         CONFIG_START_ADDR/FLASH_SECTOR_SIZE  //0 sector
#define CONFIG_SIZE                (128 * 1024)

/* Certificates (8 KB) */
#define CERT_START_ADDR             (CONFIG_START_ADDR + CONFIG_SIZE)
#define CERT_START_SECTOR             (CONFIG_START_ADDR + CONFIG_SIZE)/FLASH_SECTOR_SIZE  //32 sector
#define CERT_SIZE                  (8 * 1024)//

/* Firmware Update File (4 MB) */
#define FW_UPDATE_START_ADDR        (CERT_START_ADDR + CERT_SIZE)
#define FW_UPDATE_START_SECTOR      (CERT_START_ADDR + CERT_SIZE)/FLASH_SEC//36 SECTOR_SIZE
#define FW_UPDATE_SIZE             (4 * 1024 * 1024) //34 sector

/* Compressed File (4 MB) */
#define COMPRESSED_START_ADDR      (FW_UPDATE_START_ADDR + FW_UPDATE_SIZE)
#define COMPRESSED_START_SECTOR      (FW_UPDATE_START_ADDR + FW_UPDATE_SIZE)/FLASH_SECTOR_SIZE
#define COMPRESSED_SIZE            (4 * 1024 * 1024)  //1058


/* End of used region (1st 16 MB) */
#define USED_FLASH_END_ADDR        (SPI_FLASH_BASE_ADDR + SPI_FLASH_USED_SIZE)

//*********************************************************************

#define CMD_WRITE_ENABLE      0x06
#define CMD_WRITE_DISABLE     0x04
#define CMD_READ_STATUS1      0x05
#define CMD_WRITE_STATUS1     0x01
#define CMD_READ_STATUS2      0x35
#define CMD_FAST_READ         0x0B
#define CMD_READ_CONFIG       0x15

/*******   3-Byte Mode *********/
#define CMD_PAGE_PROGRAM         0x02
#define CMD_READ_DATA_3B         0x03
#define CMD_SECTOR_ERASE         0x20
#define CMD_BLOCK_ERASE_64K_3B   0xD8
#define CMD_BLOCK_ERASE_32K_3B   0x52
#define CMD_CHIP_ERASE           0xC7

/******** 4-Byte Mode ********/
#define CMD_PAGE_PROGRAM_4B   0x12
#define CMD_READ_DATA         0x13
#define CMD_SECTOR_ERASE_4B   0x21
#define CMD_BLOCK_ERASE_64K   0xDC
#define CMD_BLOCK_ERASE_32K   0x5C
#define CMD_ENABLE_4BYTE      0xB7
#define CMD_EXIT_4BYTE        0xE9


#define USB_PACKET_SIZE   64
#define FLASH_QUEUE_DEPTH 16

#define FLASH_CRC_OK_FLAG 0x04
#define CRC16_START_VALUE   0xFFFF
#define FILE_TIMEOUT_MS 2000
//#define CMD_READ_FLAG_STATUS  0x70

uint8_t Flash_ReadStatus(void);
void Flash_WriteStatus(uint8_t value);
void Flash_WriteEnable(void);
void Flash_WriteDisable(void);
void Flash_WaitBusy(void);
void Flash_EraseSector(uint32_t sector);
void Flash_EraseBlock64K(uint32_t address);
void Flash_sectorprog(uint32_t address, uint8_t *data, uint16_t size);
void Flash_Enter4ByteMode(void);
void read_config_reg(void);
void Flash_Exit4ByteMode(void);
void Flash_SectorErase(uint32_t address);
void Flash_Write(uint32_t address, uint8_t *data, uint16_t size);
void Flash_Read(uint32_t address, uint8_t *buffer, uint16_t size);


void USB_FLASH_upload(   ULONG *rx_actual_length);

void Flash_WriteBuffer(uint32_t sector,
                       uint16_t offset,
                       uint8_t *data,
                       uint32_t length);

void Flash_ReadBuffer(uint32_t sector,
                      uint16_t offset,
                      uint8_t *data,
                      uint32_t length);

uint32_t Flash_CountValidData(uint8_t *buf, uint32_t max_len);


typedef struct {
    uint32_t length;
    uint8_t  data[USB_PACKET_SIZE];
} flash_packet_t;
#endif /* MX25L25645_H */





#endif /* FLASH_H_ */
