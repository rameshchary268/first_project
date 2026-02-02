/*
 * Delay.h
 *
 *  Created on: Aug 25, 2025
 *      Author: SaikrishnaKarutu
 */

#ifndef DELAY_H_
#define DELAY_H_

//#include "stm32u5g9xx.h"
#include "main.h"
#include "BLE.h"


#define SW_TMR_WIFI_DLY         9
#define SW_TMR_LAST             36

#define NUM_SW_TMRS            (SW_TMR_LAST)
void my_init();
void TimeBase_Gen(TIM_HandleTypeDef *htim);
void Set_delay(uint8_t tmr_id, uint32_t delay, uint32_t *flag);

#endif /* DELAY_H_ */
