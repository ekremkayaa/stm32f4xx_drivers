/*
 * stm32f407xx_rcc_driver.h
 *
 *  Created on: Sep 15, 2025
 *      Author: ekrem
 */

#ifndef INC_STM32F407XX_RCC_DRIVER_H_
#define INC_STM32F407XX_RCC_DRIVER_H_

#include "stm32f407xx.h"

uint32_t RCC_GetPLLOutputClock(void);

//calculate apb1
uint32_t RCC_GetPCLK1Value(void);

//calc apb2
uint32_t RCC_GetPCLK2Value(void);


#endif /* INC_STM32F407XX_RCC_DRIVER_H_ */
