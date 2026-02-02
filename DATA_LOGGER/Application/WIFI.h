/*
 * WIFI.h
 *
 *  Created on: Aug 25, 2025
 *      Author: SaikrishnaKarutu
 */

#ifndef WIFI_H_
#define WIFI_H_

//#include "stm32u5g9xx.h"
#include "main.h"
#include "Delay.h"

#define WIFI_MTU                0x1000

typedef enum {
	  WIFI_STRT,
	  WIFI_INIT,
	  WIFI_FIRMWARE_UPDATE,
	  WIFI_CHIP_UPDATE,
	  WIFI_BOOT_MODE,
	  WIFI_BOOT_RECOVERY,
	  WIFI_CHECK_VERSION,
	  WIFI_READ_AWS_CERT,
	  WIFI_UPLOAD_AWS_CERT,
	  WIFI_VALIDATE_CERT,
	  WIFI_UPLOAD_DONE,
	  WIFI_SCAN,
	  WIFI_LOGIN,
	  WIFI_LOGIN_CHECK,
	  WIFI_CONNECTION_DETAILS,
	  WIFI_STRENGTH,
	  WIFI_SEND_SIGSTRENGTH,
	  WIFI_DAT_TX,
	  WIFI_DAT_RX,
	  WIFI_DAT_RX_DONE,
	  WIFI_DISCONNECT_PEER,
	  WIFI_DISCONNECT,
	  WIFI_RESET,
	  WIFI_ERR,
	  WIFI_COMM_FAIL,
	  WIFI_STOP,
	  WIFI_STOP_DONE,
	  WIFI_HALT,
	  WIFI_RST,
	  WIFI_IDLE,
	  MQTT_CONNECTION,
      CONNECT_MQTT,
	  SUBSCRIBE_TOPIC,
	  PUBLISH_MESSAGE,
	  READ_MESSAGE,
	  CERTIFICATES_AVAILABLE,
	  CONNECT_MQTT_CMD,
      READ_MESSAGE_SUCCESSFUL,
	  MQTT_CONNECTED,
} WIFI_STATE;

typedef enum {
  WIFI_CMD_MODE,
  WIFI_DATA_MODE,
  WIFI_XDATA_MODE,
} WIFI_MODE;

typedef struct {
  WIFI_STATE  state;
  WIFI_STATE  Prevstate;
  WIFI_MODE   mode;
  uint32_t    dly_flag;
  int16_t     handle;
//  uint32_t    poll_flag;
  uint8_t     fall_back;
  uint8_t     UART1ErrorDetected;
  uint8_t     RxCplt;
  uint8_t     TxCplt;
} WIFI_INFO;

typedef enum {
  UART_INIT,
  UART_TX_STRT,
  UART_TX,
  UART_TX_DONE,
  UART_RX_STRT,
  UART_RX,
  UART_RX_DONE,
  UART_ERR,
} UART_STATE;

typedef struct {
 UART_STATE  tx_state;
 UART_STATE  rx_state;
 uint32_t    poll_flag;
 uint32_t    dly_flag;
 uint32_t    resp_flag;
 uint32_t    tx_size;
 uint32_t    rx_size;
 uint32_t    tx_bytes;
 uint32_t    rx_bytes;
 uint8_t     *txBuf;
 uint8_t     *rxBuf;
 uint8_t     tx_done;
 uint8_t     rx_done;
 //uint8_t     rx_size1[];

} UART_INFO;

typedef struct {
uint32_t  poll_flag;
uint32_t  wait_flag;
uint32_t  offset;
int32_t   file_size;
uint8_t   bin_present;
uint8_t    buffer[2048];
} XMODEM_INFO;

#define X_SOH ((uint8_t)0x01u)  /**< Start Of Header (128 bytes). */
#define X_STX ((uint8_t)0x02u)  /**< Start Of Header (1024 bytes). */
#define X_EOT ((uint8_t)0x04u)  /**< End Of Transmission. */
#define X_ACK ((uint8_t)0x06u)  /**< Acknowledge. */
#define X_NAK ((uint8_t)0x15u)  /**< Not Acknowledge. */
#define X_CAN ((uint8_t)0x18u)  /**< Cancel. */
#define X_C   ((uint8_t)0x43u)  /**< ASCII "C" to notify the host we want to use CRC16. */


#define WIFI_SCAN1_WR                                       0x004A80
#define WIFI_SCAN2_WR                                       0x004B00
#define WIFI_SCAN3_WR                                       0x004B80
#define WIFI_SCAN4_WR                                       0x004C00
#define WIFI_SCAN5_WR                                       0x004C80
#define WIFI_SCAN6_WR                                       0x004D00
#define WIFI_SCAN7_WR                                       0x004D80
#define WIFI_SCAN8_WR                                       0x004E00
#define WIFI_SCAN9_WR                                       0x004E80
#define WIFI_SCAN10_WR                                      0x004F00

#define WIFI_SIGNAL1_WR                                     0x083502
#define WIFI_SIGNAL2_WR                                     0x083504
#define WIFI_SIGNAL3_WR                                     0x083506
#define WIFI_SIGNAL4_WR                                     0x083508
#define WIFI_SIGNAL5_WR                                     0x08350A
#define WIFI_SIGNAL6_WR                                     0x08350C
#define WIFI_SIGNAL7_WR                                     0x08350E
#define WIFI_SIGNAL8_WR                                     0x083510
#define WIFI_SIGNAL9_WR                                     0x083512
#define WIFI_SIGNAL10_WR                                    0x083514

#define MAX_SSIDS                    11
#define MAX_SSID_LEN                 64

typedef struct{
	uint32_t SSID_add_WR;
	uint32_t SING_add_WR;
}SSID_REGISTERS;

typedef struct{
	uint8_t SSid[64];
	uint8_t Authenication_type;
	uint16_t SSid_signal;
}SSID_Details;
extern WIFI_INFO wifi_info;

#define UART_INFO_DEFAULT (UART_INFO) {UART_INIT, UART_RX_DONE, 1, 1,0, 0, 0, 0, 0, NULL, NULL, 0, 0}
#define WIFI_INFO_DEFAULT (WIFI_INFO) {WIFI_STRT,WIFI_INIT, WIFI_CMD_MODE, 0, 0,0,0,0 }

#define SW_TMR_WIFI_DLY         9
#define DLY_WIFI_STRT           250   // 2s
#define DLY_WIFI_RST            10    // 10ms
#define DLY_WIFI_RST1           10

void HAL_UART3_TxCpltCallback(UART_HandleTypeDef *huart);
void HAL_UART3_RxCpltCallback(UART_HandleTypeDef *huart);
void HAL_UART3_ErrorCallback(UART_HandleTypeDef *huart);
void WIFI_Process(void);
void Wifi_init(void);
void build_xmodem_packet_1K(uint8_t *payload,uint16_t payload_len,uint8_t pkt_num,uint8_t *out_buf);


#endif /* WIFI_H_ */
