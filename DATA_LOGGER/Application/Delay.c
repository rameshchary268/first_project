/*
 * Delay.c
 *
 *  Created on: Aug 25, 2025
 *      Author: SaikrishnaKarutu
 */

#include "WIFI.h"
#include "Delay.h"
#include "BLE.h"
#include "app_threadx.h"

uint32_t sw_tmr_active[NUM_SW_TMRS];
uint32_t *sw_tmr_flag[NUM_SW_TMRS];
uint32_t sw_tmr_count[NUM_SW_TMRS];

extern TIM_HandleTypeDef htim6;

void Set_delay(uint8_t tmr_id, uint32_t delay, uint32_t *flag)
{
  sw_tmr_active[tmr_id] = 1;
  sw_tmr_flag[tmr_id] = flag;
  sw_tmr_count[tmr_id] = delay;
  *sw_tmr_flag[tmr_id] = 0;
}

void TimeBase_Gen(TIM_HandleTypeDef *htim)
{
  uint8_t i;

  for (i=0; i<=NUM_SW_TMRS; i++)
   {
     if (sw_tmr_active[i] == 1)
     {
       if (--sw_tmr_count[i] == 0)
       {
         *sw_tmr_flag[i] = 1;
         sw_tmr_active[i] = 0;
       }
     }
   }
}

//void my_init()
//{
//	Wifi_init();
//	//BLE_init();
//
//if (HAL_TIM_RegisterCallback(&htim6, HAL_TIM_PERIOD_ELAPSED_CB_ID, TimeBase_Gen) == HAL_OK)
// {
//   // Successfully added the call-back function
//	HAL_TIM_Base_Start_IT(&htim6);        // Start Timer3
//   HAL_NVIC_EnableIRQ(TIM6_IRQn);        // Enable Timer3 interrupt
// }
////Set_delay(SW_TMR_WIFI_DLY, DLY_WIFI_RST, &wifi_info.dly_flag);
//}

//void call_fun()
//{
//
//	  if(wifi_info.dly_flag)
//		  {
//			  HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_2);
//
//			  wifi_info.dly_flag =0;
//			  Set_delay(SW_TMR_WIFI_DLY, DLY_WIFI_RST, &wifi_info.dly_flag);
//		  }
//}

