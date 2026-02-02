
/*
 * WIFI.c
 *
 *  Created on: Aug 25, 2025
 *      Author: SaikrishnaKarutu
 */
#include "WIFI.h"
#include "string.h"
#include "main.h"
#include "Delay.h"
#include "stdbool.h"
#include "AT_CMD.h"

uint8_t   wifi_tx_bfr1[3*WIFI_MTU] = {0};
uint8_t   wifi_tx_bfr[1*WIFI_MTU] = {0};//max 3times
uint8_t   wifi_rx_bfr[7*WIFI_MTU] = {0};
uint8_t   wifi_rx_copy[7 * WIFI_MTU] = {0};
uint8_t   wifi_data_bfr[10*WIFI_MTU] = {0};
uint8_t flag = 0;
int rssi_value=0;
char rssi_val[10];
uint16_t read_size=0;
uint8_t wifi_count = 0;
bool Rx_flag = 0;
uint32_t h=0;
uint16_t wifi_rx_size =0;
uint8_t bad_rssi_value=0;
uint8_t match_found=0;
uint8_t wifi_uart_rx_enable = 0;
static uint16_t j=0;
extern uint8_t retry_count;
extern BLE_INFO  BLE_info;
extern UART_HandleTypeDef huart1;

WIFI_INFO  wifi_info;
//WIFI_CFG   wifi_cfg;
UART_INFO  UART2_info;
SSID_Details Wifi_ssid[11];

SSID_REGISTERS SSID_address[]={
		{WIFI_SCAN1_WR,WIFI_SIGNAL1_WR},
		{WIFI_SCAN2_WR,WIFI_SIGNAL2_WR},
		{WIFI_SCAN3_WR,WIFI_SIGNAL3_WR},
		{WIFI_SCAN4_WR,WIFI_SIGNAL4_WR},
		{WIFI_SCAN5_WR,WIFI_SIGNAL5_WR},
		{WIFI_SCAN6_WR,WIFI_SIGNAL6_WR},
		{WIFI_SCAN7_WR,WIFI_SIGNAL7_WR},
		{WIFI_SCAN8_WR,WIFI_SIGNAL8_WR},
		{WIFI_SCAN9_WR,WIFI_SIGNAL9_WR},
		{WIFI_SCAN10_WR,WIFI_SIGNAL10_WR},
};

char  *WiFi_Init_Seq[] =
{
   AT_CMD_STA_USERID,
   AT_CMD_STA_PASSWD,
};

char *MQTT_SUB_READ_SEQ[]=
{
	AT_MQTT_SUBSCRIBE,
	AT_READ_MESSAGE,
};

char *MQTT_Init_Seq[]=
{
		AT_CERT_CHECK,
		AT_TLS_CONFIG,
		AT_TLS_CONNECTION,
		AT_MQTT_CONNECT,
};
char *Wifi_enter_at_seq[]=
{
	AT_ENTER_CMD_MODE,
	AT_CMD_RESET,
};
//WIFI_INFO wifi_info = WIFI_INFO_DEFAULT;

//char  *WIFI_UPLOAD_CERT[]={
//  AT_UPLOAD_CA_CERT ,
//  AT_UPLOAD_DEVICE_CERT,
//  AT_UPLOAD_PRIVATE_KEY,
//};

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	if (huart == &huart1)
	{
		wifi_info.RxCplt = 1;
		BLE_info.RxCplt = 1;
		UART2_info.rx_size = Size; // Store actual size

		//memset(wifi_rx_copy, 0, 7 * WIFI_MTU);
		 if(read_size<28600)
		 {
			 memcpy(&wifi_rx_copy[read_size], wifi_rx_bfr, Size);
		 }

		 read_size+=Size;

//    if(wifi_uart_rx_enable)
//    {
	 HAL_UARTEx_ReceiveToIdle_IT(&huart1, wifi_rx_bfr, 7 * WIFI_MTU);
   // }
		// HAL_UARTEx_ReceiveToIdle_IT(&huart1, &wifi_rx_bfr[0], UART2_info.rx_size);
	}
}
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart == &huart1)
	{
		 wifi_info.TxCplt = 1;
		 BLE_info.TxCplt = 1;
	}
}
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
	if (huart == &huart1)
	{
		wifi_info.UART2ErrorDetected = 1;
    	wifi_info.state=WIFI_COMM_FAIL;

    	BLE_info.UART2ErrorDetected = 1;
    	BLE_info.state=WIFI_COMM_FAIL;
	}
}
void Wifi_init(void)
{
  // Configurations for up to a maximum of 10 config IDs set
  wifi_info = WIFI_INFO_DEFAULT;
  huart1.TxCpltCallback = HAL_UART_TxCpltCallback;
  huart1.RxEventCallback = HAL_UARTEx_RxEventCallback;
  huart1.ErrorCallback = HAL_UART_ErrorCallback;
  memset(&wifi_tx_bfr[0], 0x00, sizeof(wifi_tx_bfr));

}

uint8_t Check_CTS(void)
{
  return (((huart1.Instance->ISR & USART_ISR_CTS) != 0) ? 0:1);
}

void Assert_RTS(void)
{
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12, GPIO_PIN_RESET);
}

void Deassert_RTS(void)
{
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12, GPIO_PIN_SET);
}


 void WIFI_Process(void)
{
	static int32_t i = 0;
	switch (wifi_info.state)
	{
	//////////////////////////////////
	// One-time initialization process
	//////////////////////////////////
	case WIFI_STRT:
	    if (flag == 0)
	    {
	        Set_delay(SW_TMR_WIFI_DLY, DLY_WIFI_RST, &wifi_info.dly_flag);
	        flag = 1;   // mark that we have set the delay
	    }
	    else if ((wifi_info.dly_flag) && (flag == 1))
	    {
	        flag = 2;
	        wifi_info.RxCplt = 0;
	        i = 0;
	    }
	else if((flag == 2)&&(wifi_info.dly_flag))
	{
		//Deassert_RTS();
		flag=0;
		wifi_info.state=WIFI_INIT;
		Set_delay(SW_TMR_WIFI_DLY, DLY_WIFI_RST, &wifi_info.dly_flag);
	}
	else
	{
		//do nothing.
	}
	break;

	case WIFI_INIT:
		if (flag ==0)
		{
			read_size = 0;
			UART2_info.rx_size =15;
			memset(&wifi_tx_bfr[0], 0x00, sizeof(wifi_tx_bfr));
			strcpy((char*) &wifi_tx_bfr[0], "AT\r\n");
			UART2_info.tx_size=strlen((char*)&wifi_tx_bfr[0]);
			wifi_info.RxCplt = 0;
			HAL_UART_Transmit_IT(&huart1, &wifi_tx_bfr[0], UART2_info.tx_size);
			HAL_UARTEx_ReceiveToIdle_IT(&huart1, &wifi_rx_bfr[0], UART2_info.rx_size);
			flag =1;

			Set_delay(SW_TMR_WIFI_DLY, DLY_WIFI_RST, &wifi_info.dly_flag);
		}
		else if ((wifi_info.RxCplt == 1) && (flag == 1))
		{
			if(strstr((char*)wifi_rx_bfr, "OK") != NULL)
			{
			flag = 0;
			wifi_info.state = WIFI_CHECK_VERSION;
			//Set_delay(SW_TMR_WIFI_DLY, DLY_WIFI_RST, &wifi_info.dly_flag);
			}
			else
			{
				wifi_info.state = WIFI_INIT;
				flag = 0;
			}
		}
	    else
	    {

		}
	    break;

	case WIFI_CHECK_VERSION:
			if ((flag == 0))
			{
				flag = 1;
				wifi_info.TxCplt = 0;
				wifi_info.RxCplt = 0;
				memset(wifi_rx_bfr, 0x00, 7 * WIFI_MTU);

			} else if (flag == 1)
			{
				read_size =0;
				flag =2;
				Set_delay(SW_TMR_WIFI_DLY, DLY_WIFI_RST1, &wifi_info.dly_flag);
			}
			else if ((flag == 2) && (wifi_info.dly_flag))
			{
				flag = 3;

			strcpy((char*) &wifi_tx_bfr[5], AT_CMD_BLE_MODE);
			UART2_info.tx_size = strlen((char*) AT_CMD_BLE_MODE);
			//AT_req_cmd();
			UART2_info.tx_size = 100;
			HAL_UART_Transmit_IT(&huart1, &wifi_tx_bfr[0], UART2_info.tx_size);
			}
			else if ((flag == 3) && (wifi_info.TxCplt == 1))
			{
				UART2_info.rx_size = 100;
				//wifi_info.RxCplt = 0;
				HAL_UARTEx_ReceiveToIdle_IT(&huart1, &wifi_rx_bfr[0], UART2_info.rx_size);
				Set_delay(SW_TMR_WIFI_DLY, DLY_WIFI_RST1, &wifi_info.dly_flag);
			}
			if ((wifi_info.RxCplt == 1) && (flag == 3))
			{
				if (strstr((char*) wifi_rx_bfr, "OK") != NULL) {
					wifi_info.state = WIFI_LOGIN;
					flag = 0;
				} else
				{
					wifi_info.state = WIFI_CHECK_VERSION;
					flag = 0;
				}
			}
			else
			{

			}
		     break;
		case WIFI_SCAN:
		{
			//uint16_t m = 0;
			//uint8_t ssid_buf[10] = { 0 };
			if ((wifi_info.dly_flag) && (flag == 0))
			{
				//uint8_t ssid_buf[10]={0};
				i = 0;
				//j=0;
				flag = 1;
			}
			else if (flag == 1)
			{
				read_size=0;
				wifi_info.TxCplt = 0;
				wifi_info.RxCplt = 0;
				flag = 2;
				Set_delay(SW_TMR_WIFI_DLY, 10, &wifi_info.dly_flag);
			}
			else if ((flag == 2) && (wifi_info.dly_flag))
			{
				flag = 3;
				wifi_uart_rx_enable = 1;
			memset(&wifi_tx_bfr[0], 0x00, sizeof(wifi_tx_bfr));
			//memset(&wifi_rx_bfr[0], 0x00, 7 * WIFI_MTU);
			strcpy((char*) &wifi_tx_bfr[5], AT_SCAN_STATIONS);
			UART2_info.tx_size = strlen((char*) AT_SCAN_STATIONS);
			//AT_req_cmd();
			UART2_info.tx_size = 100;
			HAL_UART_Transmit_IT(&huart1, &wifi_tx_bfr[0], UART2_info.tx_size);

			}
			else if ((flag == 3) && (wifi_info.TxCplt == 1))
			{
				flag = 4;
				//Assert_RTS();
				UART2_info.rx_size = 2048;

				HAL_UARTEx_ReceiveToIdle_IT(&huart1, wifi_rx_bfr, UART2_info.rx_size);
				//wifi_info.RxCplt = 0;
				Set_delay(SW_TMR_WIFI_DLY, 2000, &wifi_info.dly_flag);
				}
			else if(wifi_info.dly_flag == 1 && flag == 4)
			{
				flag =3;
				//wifi_info.RxCplt = 0;
	//            Set_delay(SW_TMR_WIFI_DLY, 10, &wifi_info.dly_flag);
	//            flag =5;
	//		}
	//		else if ((flag == 5) && wifi_info.RxCplt == 1)
	//		{
			    uint16_t y = 0;
			    uint16_t k = 0, m = 0;
			    uint8_t ssid_buf[16] = {0};

			    for (y = 0; y < MAX_SSIDS; y++)
			    {
			        memset((char*)Wifi_ssid[y].SSid, 0x00, sizeof(Wifi_ssid[y].SSid));
			        Wifi_ssid[y].Authenication_type = 0;
			        Wifi_ssid[y].SSid_signal = 0;
			    }

			    wifi_count = 0; // reset count
			    y = 0;

			    while (k < read_size && y < MAX_SSIDS)
			    {
			        if ((wifi_rx_copy[k] == ',') && (wifi_rx_copy[k+1] == '\"'))
			        {
			            k +=2;
			            m = 0;
			            while (m < MAX_SSID_LEN-1 && k < read_size && wifi_rx_copy[k] != '\"')
			            {
			                Wifi_ssid[y].SSid[m++] = wifi_rx_copy[k++];
			            }
			            Wifi_ssid[y].SSid[m] = '\0'; // Null terminate

			            if (Wifi_ssid[y].SSid[0] == '\0')
			            {
			                continue;
			            }
			            k+=3;
			            if (k < read_size && (wifi_rx_copy[k] == ',') && (wifi_rx_copy[k+1] == '-'))
			            {
			            k++;
			            }
			            // ---- Extract RSSI ----
			            m = 0;
			            while (m < sizeof(ssid_buf)-1 && k < read_size && wifi_rx_copy[k] != ',')
			            {
			                ssid_buf[m++] = wifi_rx_copy[k++];
			            }
			            ssid_buf[m] = '\0';
			            Wifi_ssid[y].SSid_signal = atoi((const char*)ssid_buf);

			            // ---- Extract Authentication Type ----
			            k++;
			            memset(ssid_buf, 0, sizeof(ssid_buf));
			            m = 0;
			            while (m < sizeof(ssid_buf)-1 && k < read_size && wifi_rx_copy[k] != ',')
			            {
			                ssid_buf[m++] = wifi_rx_copy[k++];
			            }
			            ssid_buf[m] = '\0';
			            Wifi_ssid[y].Authenication_type = atoi(ssid_buf);

			            // ---- Next SSID ----
			            y++;
			            //wifi_count++;
						if (y > 10)
						{
							match_found = 1;
							break;
						}
			        }
			        k++;
		       }
			    if (Wifi_ssid[0].SSid[0] != '\0')
			    {
			        // First SSID is valid, go to next state
			        wifi_info.state = WIFI_LOGIN;
			        flag =0;
			    }
			    else
			    {
			    	wifi_info.state = WIFI_SCAN;
			        flag = 0;
			    }
//				if (strstr((char*) wifi_rx_copy, "OK") != NULL)   //SSID's are not storing in array because of this need to check this if condition
//				{
//					wifi_info.state = WIFI_LOGIN;
//				} else {
//					wifi_info.state = WIFI_RESET;
//					flag = 0;
//				}
//				flag = 0;
			memset(wifi_rx_copy, 0x00, 7 * WIFI_MTU);
			}
	//		    if(match_found==1)
	//		    {
	//		       int8_t q;
	//				for (uint8_t p = 0; p < y; p++) //insertion sorting
	//						{
	//					memcpy(&Wifi_ssid[10], &Wifi_ssid[p], sizeof(Wifi_ssid[p]));
	//					q = p;
	//					while (q > 0
	//							&& Wifi_ssid[q - 1].SSid_signal
	//									> Wifi_ssid[10].SSid_signal
	//							&& Wifi_ssid[q].SSid_signal != 0) {
	//						memcpy(&Wifi_ssid[q], &Wifi_ssid[q - 1],
	//								sizeof(Wifi_ssid[p]));
	//						q--;
	//					}
	//					memcpy(&Wifi_ssid[q], &Wifi_ssid[10], sizeof(Wifi_ssid[p]));
	//				}
			}
		break;
		case WIFI_LOGIN:
		{
		    if ((wifi_info.dly_flag) && (flag == 0))
		    {
		        flag = 1;
		        i = 0;
		        h = 0;
		        j = 0;
		    }
		    else if (flag == 1)
		    {
		        wifi_info.TxCplt = 0;
		        wifi_info.RxCplt = 0;
		        match_found = 0;
		        flag = 2;
		    }
		    else if ((flag == 2) && (wifi_info.dly_flag))
		    {
		        read_size = 0;
		        wifi_uart_rx_enable = 0;

		        memset(wifi_rx_copy, 0, 7 * WIFI_MTU);
		        memset(wifi_rx_bfr,  0, 7 * WIFI_MTU);
		        memset(wifi_tx_bfr,  0, sizeof(wifi_tx_bfr));

		        UART2_info.tx_size = strlen((char*)AT_CMD_BLE_CONNECT);
		        strcpy((char*)&wifi_tx_bfr[5], AT_CMD_BLE_CONNECT);
		        HAL_UART_Transmit_IT(&huart1,&wifi_tx_bfr[5],UART2_info.tx_size);
		        Set_delay(SW_TMR_WIFI_DLY, 2000, &wifi_info.dly_flag);
		        flag = 3;   // Wait for Tx to complete
		    }
		    else if ((flag == 3) && (wifi_info.dly_flag == 1))
		    {
		        UART2_info.rx_size = 7 * WIFI_MTU;
		        wifi_info.RxCplt = 0;
		        HAL_UARTEx_ReceiveToIdle_IT(&huart1,wifi_rx_bfr,UART2_info.rx_size);
		        Set_delay(SW_TMR_WIFI_DLY, 2000, &wifi_info.dly_flag);
		        flag = 4;
		    }
		    else if ((flag == 4) && (wifi_info.dly_flag))
		    {
		        if (wifi_info.RxCplt == 1)
		        {
		            strcpy((char*)wifi_rx_copy, (char*)wifi_rx_bfr);
		        }
		        if (strstr((char*)wifi_rx_copy, "+UEBTC:") != NULL)
		        {
		            match_found = 1;
		        }
		        if (match_found == 1)
		        {
		            wifi_info.state = WIFI_LOGIN_CHECK;
		            Set_delay(SW_TMR_WIFI_DLY, 00, &wifi_info.dly_flag);

		            read_size = 0;
		            flag = 0;
		            j = 0;
		        }
		        else
		        {
		            read_size = 0;
		            flag = 2;    // Retry
		        }
		    }
		}
		break;


	case WIFI_LOGIN_CHECK:
			{
			if ((wifi_info.dly_flag) && (flag == 0))
			{
				flag = 1;
				i = 0;
				h = 0;
				j = 0;
			}
			else if (flag == 1)
			{
				wifi_info.TxCplt = 0;
				wifi_info.RxCplt = 0;
				match_found = 0;
				flag = 2;
			}
			else if ((flag == 2) && (wifi_info.dly_flag))
			{
				read_size = 0;
				memset(wifi_rx_copy, 0, 7 * WIFI_MTU);
				memset(wifi_rx_bfr, 0, 7 * WIFI_MTU);
				memset(wifi_tx_bfr, 0, sizeof(wifi_tx_bfr));

				UART2_info.tx_size = strlen((char*) AT_CMD_BLE_CONNECTED);
				strcpy((char*) &wifi_tx_bfr[5], AT_CMD_BLE_CONNECTED);

				HAL_UART_Transmit_IT(&huart1, &wifi_tx_bfr[5], UART2_info.tx_size);
				flag = 3;
			}
			else if ((flag == 3) && (wifi_info.TxCplt == 1))
			{
				UART2_info.rx_size = 7 * WIFI_MTU;
				HAL_UARTEx_ReceiveToIdle_IT(&huart1, wifi_rx_bfr, UART2_info.rx_size);

				wifi_info.RxCplt = 0;
				Set_delay(SW_TMR_WIFI_DLY, 1000, &wifi_info.dly_flag);
				flag = 4;
			}
			else if ((flag == 4) && (wifi_info.dly_flag))
			{
			   if ((strstr((char*) wifi_rx_copy, "+UBTGPSD:") != NULL))
			   {
				 wifi_info.state = WIFI_CONNECTION_DETAILS;
				 flag = 0;
			   }
	//				else if ((strstr((char*)wifi_rx_copy, "+UEWSND") != NULL))
	//				{
	//					wifi_info.state = WIFI_DISCONNECT;
	//				}
			  else
			  {
				retry_count++;
			   if (retry_count >= 4)
			   {
				flag = 0;
				retry_count = 0;
				//BLE_info.state = BLE_INIT;
				wifi_info.state = WIFI_LOGIN;
			   }
			   else
			   {
				wifi_info.state = WIFI_LOGIN_CHECK;
				flag = 0;
			   }
			 }
		 }
	   }
	break;
//	case WIFI_DISCONNECT:
//	{
//		if((flag ==0) && (wifi_info.dly_flag))
//		{
//		if ((strstr((char*)wifi_rx_copy, "+UEWSND") != NULL))
//	    {
//			wifi_info.state = WIFI_LOGIN;
//	    }
//		else
//		{
//		    wifi_info.state = WIFI_CONNECTION_DETAILS;
//		}
//		}
//	}
//	break;

	case WIFI_CONNECTION_DETAILS:
	{
		if ((flag == 0) && (wifi_info.dly_flag))
		{
			flag = 1;
			i = 0;
			j = 0;
		} else if (flag == 1)
		{
			wifi_info.TxCplt = 0;
			wifi_info.RxCplt = 0;
			match_found = 0;
			flag = 2;
		}
		else if ((flag == 2) && (wifi_info.dly_flag))
		{
			// 📌 Clear buffers before sending new command
			read_size = 0;
			//memset(wifi_rx_copy, 0, 7 * WIFI_MTU);
			memset(wifi_rx_bfr, 0, 7 * WIFI_MTU);
			memset(wifi_tx_bfr, 0, sizeof(wifi_tx_bfr));

			UART2_info.tx_size = strlen((char*) AT_CMD_CONNECTION_DETAILS);
			strcpy((char*) &wifi_tx_bfr[5], AT_CMD_CONNECTION_DETAILS);

			HAL_UART_Transmit_IT(&huart1, &wifi_tx_bfr[5], UART2_info.tx_size);

			flag = 3;   // Go wait for Tx complete
		}
		else if ((flag == 3) && (wifi_info.TxCplt == 1))
		{
			// After TX done, start RX
			UART2_info.rx_size = 7 * WIFI_MTU;
			HAL_UARTEx_ReceiveToIdle_IT(&huart1, wifi_rx_bfr, UART2_info.rx_size);
			Set_delay(SW_TMR_WIFI_DLY, 100, &wifi_info.dly_flag);
			flag = 4;
		}
		else if ((flag == 4) && (wifi_info.dly_flag))
		{
			if ((strstr((char*) wifi_rx_copy, "+UWSNST:") != NULL)
					&& (wifi_info.dly_flag))
			{
				wifi_info.state = WIFI_STRENGTH;
				flag = 0;
			} else
			{
				wifi_info.state = WIFI_COMM_FAIL;
				flag = 0;
			}
		}
	}
	break;

	case WIFI_STRENGTH:
	{
		if ((flag == 0) && (wifi_info.dly_flag))
		{
			flag = 1;
			i = 0;
			j = 0;
		}
		else if (flag == 1)
		{
			wifi_info.TxCplt = 0;
			wifi_info.RxCplt = 0;
			match_found = 0;
			flag = 2;
		}
		else if ((flag == 2) && (wifi_info.dly_flag))
		{
			// 📌 Clear buffers before sending new command
			read_size = 0;
			//memset(wifi_rx_copy, 0, 7 * WIFI_MTU);
			memset(wifi_rx_bfr, 0, 7 * WIFI_MTU);
			memset(wifi_tx_bfr, 0, sizeof(wifi_tx_bfr));

			UART2_info.tx_size = strlen((char*) AT_CMD_SIGNAL_STRENGTH);
			strcpy((char*) &wifi_tx_bfr[5], AT_CMD_SIGNAL_STRENGTH);

			HAL_UART_Transmit_IT(&huart1, &wifi_tx_bfr[5], UART2_info.tx_size);

			flag = 3;   // Go wait for Tx complete
		}
		else if ((flag == 3) && (wifi_info.TxCplt == 1))
		{
			// After TX done, start RX
			UART2_info.rx_size = 7 * WIFI_MTU;
			HAL_UARTEx_ReceiveToIdle_IT(&huart1, wifi_rx_bfr,UART2_info.rx_size);
			Set_delay(SW_TMR_WIFI_DLY, 100, &wifi_info.dly_flag);
			flag = 4;
		}
		else if ((flag == 4) && (wifi_info.dly_flag))
		{
			if ((strstr((char*) wifi_rx_copy, "+UWSST:") != NULL) && (wifi_info.dly_flag))
			{
				wifi_info.state = WIFI_SEND_SIGSTRENGTH;
				flag = 0;
			} else
			{
				wifi_info.state = WIFI_COMM_FAIL;
				flag = 0;
			}
		}
	}
	break;

	case WIFI_SEND_SIGSTRENGTH:
	{
		rssi_value = atoi(rssi_val);
		if ((rssi_value <= 55))
		{
			rssi_value = 5;
		} else if ((rssi_value >= 56) && ((rssi_value <= 60)))
		{
			rssi_value = 4;
		} else if ((rssi_value >= 61) && ((rssi_value <= 65)))
		{
			rssi_value = 3;
		} else if ((rssi_value >= 66) && ((rssi_value <= 70)))
		{
			rssi_value = 2;
		} else if (rssi_value == 32768)
		{
			bad_rssi_value = 1;
			rssi_value = 0;
		}
		//wifi_info.state = MQTT_CONNECTION;
	}
	break;

	case MQTT_CONNECTION:
	 {
		if ((flag == 0) && (wifi_info.dly_flag)) {
			flag = 1;
			i = 0;
			j = 0;
		} else if (flag == 1) {
			wifi_info.TxCplt = 0;
			wifi_info.RxCplt = 0;
			match_found = 0;
			flag = 2;
		} else if ((flag == 2) && (wifi_info.dly_flag)) {
			// 📌 Clear buffers before sending new command
			read_size = 0;
			memset(wifi_rx_copy, 0, 7 * WIFI_MTU);
			memset(wifi_rx_bfr, 0, 7 * WIFI_MTU);
			memset(wifi_tx_bfr, 0, sizeof(wifi_tx_bfr));
			UART2_info.tx_size = strlen((char*) MQTT_Init_Seq[j]);
			strcpy((char*) &wifi_tx_bfr[5],MQTT_Init_Seq[j]);

			HAL_UART_Transmit_IT(&huart1, &wifi_tx_bfr[5], UART2_info.tx_size);

			flag = 3;   // Go wait for Tx complete
		}
		else if ((flag == 3) && (wifi_info.TxCplt == 1))
		{
			// After TX done, start RX
			UART2_info.rx_size = 7 * WIFI_MTU;
			HAL_UARTEx_ReceiveToIdle_IT(&huart1, wifi_rx_bfr,UART2_info.rx_size);
			Set_delay(SW_TMR_WIFI_DLY, 1000, &wifi_info.dly_flag);
			flag = 4;
		}
		else if ((flag == 4) && (wifi_info.dly_flag))
		{
			if (strstr((char*) wifi_rx_copy, "OK") != NULL) {
				match_found = 1;
			}
			if (match_found)
			{
				j++; // next command
				if (j >= 4)
				{
					wifi_info.state = CONNECT_MQTT;
					Set_delay(SW_TMR_WIFI_DLY, 5000, &wifi_info.dly_flag);
					read_size = 0;
					flag = 0;
					j = 0;
				} else {
					read_size = 0;
					// memset(wifi_rx_copy, 0, 7 * WIFI_MTU);
					flag = 2;
				}
			} else {

				if (++i >= 4)
				{
					wifi_info.state = MQTT_CONNECTION;
					flag = 0;
					j = 0;
				} else {
					// Clear buffers and retry
					read_size = 0;
					// memset(wifi_rx_copy, 0, 7 * WIFI_MTU);
					flag = 2;
				}
			}
		}
	 }
	 break;

	case CONNECT_MQTT:
	{
	    if ((flag == 0) && (wifi_info.dly_flag))
	    {
	        static uint8_t retry_count = 0;
	        static uint8_t success_flag = 0;

	        // Check for expected response
	        if (strstr((char*)wifi_rx_copy, "+UEMQC:0") != NULL)
	        {
	            success_flag = 1;
	        }

	        retry_count++;

	        if (success_flag == 1)  // At least one success
	        {
	            wifi_info.state = MQTT_CONNECTED;
	            retry_count = 0;
	            success_flag = 0;
	            flag = 0;
	            Set_delay(SW_TMR_WIFI_DLY, 10, &wifi_info.dly_flag);
	        }
	        else if (retry_count >= 3)  // Exhausted retries without success
	        {
	            wifi_info.state = WIFI_IDLE;
	            BLE_info.state = BLE_INIT;
	            retry_count = 0;
	            success_flag = 0;
	            flag = 0;
	        }
	        else
	        {
	            // Retry MQTT connection
	            wifi_info.state = MQTT_CONNECTION;
	            flag = 0;
	        }
	    }
	}
	    break;


	case MQTT_CONNECTED:
	{
		wifi_info.state = SUBSCRIBE_TOPIC;
	}
	break;

	case SUBSCRIBE_TOPIC:
	{
		if ((flag ==0) && (wifi_info.dly_flag))
		{
			flag = 1;
			i = 0;
			j = 0;
		} else if (flag == 1) {
			wifi_info.TxCplt = 0;
			wifi_info.RxCplt = 0;
			match_found = 0;
			flag = 2;
		} else if ((flag == 2) && (wifi_info.dly_flag))
		{
			// 📌 Clear buffers before sending new command
			read_size = 0;
			memset(wifi_rx_copy, 0, 7 * WIFI_MTU);
			memset(wifi_rx_bfr, 0, 7 * WIFI_MTU);
			memset(wifi_tx_bfr, 0, sizeof(wifi_tx_bfr));

			UART2_info.tx_size = strlen((char*) AT_MQTT_SUBSCRIBE);
			strcpy((char*) &wifi_tx_bfr[5], AT_MQTT_SUBSCRIBE);

			HAL_UART_Transmit_IT(&huart1, &wifi_tx_bfr[5], UART2_info.tx_size);

			flag = 3;   // Go wait for Tx complete
		} else if ((flag == 3) && (wifi_info.TxCplt == 1))
		{
			// After TX done, start RX
			UART2_info.rx_size = 100;
			HAL_UARTEx_ReceiveToIdle_IT(&huart1, wifi_rx_bfr,UART2_info.rx_size);
			Set_delay(SW_TMR_WIFI_DLY, 100, &wifi_info.dly_flag);
			flag = 4;
		}
		else if ((flag ==4) && (wifi_info.dly_flag))
		{
		  if (strstr((char*) wifi_rx_copy, "OK") != NULL)
		{
			wifi_info.state= PUBLISH_MESSAGE;
			flag =0;
		}
		else
		{
		  wifi_info.state= MQTT_CONNECTED;
		  flag =0;
		}
     }
	}
	break;

	case PUBLISH_MESSAGE:
	{
		if ((flag == 0) && (wifi_info.dly_flag))
		{
			flag = 1;
			i = 0;
			j = 0;
		} else if (flag == 1) {
			wifi_info.TxCplt = 0;
			wifi_info.RxCplt = 0;
			match_found = 0;
			flag = 2;
		} else if ((flag == 2) && (wifi_info.dly_flag)) {
			// 📌 Clear buffers before sending new command
			read_size = 0;
			memset(wifi_rx_copy, 0, 7 * WIFI_MTU);
			memset(wifi_rx_bfr, 0, 7 * WIFI_MTU);
			memset(wifi_tx_bfr, 0, sizeof(wifi_tx_bfr));
			UART2_info.tx_size = strlen((char*) AT_MQTT_PUBLISH);

			strcpy((char*) &wifi_tx_bfr[5], AT_MQTT_PUBLISH);

			HAL_UART_Transmit_IT(&huart1, &wifi_tx_bfr[5], UART2_info.tx_size);

			flag = 3;   // Go wait for Tx complete
		} else if ((flag == 3) && (wifi_info.TxCplt == 1))
		{
			// After TX done, start RX
			UART2_info.rx_size = 7 * WIFI_MTU;
			HAL_UARTEx_ReceiveToIdle_IT(&huart1, wifi_rx_bfr,UART2_info.rx_size);
			Set_delay(SW_TMR_WIFI_DLY, 5000, &wifi_info.dly_flag);
			flag = 4;
		}
		else if ((flag == 4) && (wifi_info.dly_flag))
		{
			if (strstr((char*) wifi_rx_copy, "+UEMQDA:") != NULL)
			{
			   wifi_info.state= READ_MESSAGE;
			   flag =0;
			}
			else
			{
			   wifi_info.state= PUBLISH_MESSAGE;
			   flag =0;
			}
		}
	}
	break;

	case READ_MESSAGE:
	{
		if ((flag == 0) && (wifi_info.dly_flag))
		{
			flag = 1;
			i = 0;
			j = 0;
		}
		else if (flag == 1)
		{
			wifi_info.TxCplt = 0;
			wifi_info.RxCplt = 0;
			match_found = 0;
			flag = 2;
		}
		else if ((flag == 2) && (wifi_info.dly_flag))
		{
			// 📌 Clear buffers before sending new command
			read_size = 0;
			memset(wifi_rx_copy, 0, 7 * WIFI_MTU);
			memset(wifi_rx_bfr, 0, 7 * WIFI_MTU);
			memset(wifi_tx_bfr, 0, sizeof(wifi_tx_bfr));
			UART2_info.tx_size = strlen((char*) AT_READ_MESSAGE);

			strcpy((char*) &wifi_tx_bfr[5], AT_READ_MESSAGE);
			HAL_UART_Transmit_IT(&huart1, &wifi_tx_bfr[5], UART2_info.tx_size);
			flag = 3;   // Go wait for Tx complete
		}
		else if ((flag == 3) && (wifi_info.TxCplt == 1))
		{
			// After TX done, start RX
			UART2_info.rx_size = 7 * WIFI_MTU;
			HAL_UARTEx_ReceiveToIdle_IT(&huart1, wifi_rx_bfr,
					UART2_info.rx_size);
			Set_delay(SW_TMR_WIFI_DLY, 500, &wifi_info.dly_flag);
			flag = 4;
		}
		else if ((flag == 4) && (wifi_info.dly_flag))
		{
			if (strstr((char*) wifi_rx_copy, "+UMQRB:") != NULL)
			{
				wifi_info.state = READ_MESSAGE_SUCCESSFUL;
				flag = 0;
			}
			else
			{
				wifi_info.state = SUBSCRIBE_TOPIC;
				flag = 0;
			}
		}
	}
	break;
	case WIFI_IDLE:
	{
	    if (BLE_info.state == READ_MESSAGE_SUCCESSFUL)
	    {
	        // Restart WiFi process from beginning
	        wifi_info.state = WIFI_STRT;
	        flag = 0;
	        retry_count = 0;
	    }
	    else
	    {
	        // Stay here
	        wifi_info.state = WIFI_IDLE;
	    }
	}
	break;


	default:
	// Do nothing. Just wait to die (or) mains power restoration
		break;
	}
}





