/*
 * stm32f407xx_gpio_driver.h
 *
 *  Created on: Aug 5, 2025
 *      Author: ekrem
 */

#ifndef INC_STM32F407XX_GPIO_DRIVER_H_
#define INC_STM32F407XX_GPIO_DRIVER_H_

#include "stm32f407xx.h"

typedef struct
{
	uint8_t GPIO_PinNumber;			/*!< possible values from @GPIO_PIN_NUMBERS >*/
	uint8_t GPIO_PinMode;			/*!< possible values from @GPIO_PIN_MODES >*/
	uint8_t GPIO_PinSpeed;			/*!< possible values from @GPIO_PIN_SPEED >*/
	uint8_t GPIO_PinPuPdControl;	/*!< possible values from @GPIO_PULL_UP_PULL_DOWN >*/
	uint8_t GPIO_PinOpType;			/*!< possible values from @GPIO_OTYPE >*/
	uint8_t GPIO_PinAltFunMode;
}GPIO_PinConfig_t;


typedef struct
{
	GPIO_RegDef_t *pGPIOx;       		/*!< This holds the base address of the GPIO port to which the pin belongs >*/
	GPIO_PinConfig_t GPIO_PinConfig;   /*!< This holds GPIO pin configuration settings >*/

}GPIO_Handle_t;


/*
 * @GPIO_PIN_MODES
 * GPIO pin modes
 */
#define GPIO_MODE_IN 				0
#define GPIO_MODE_OUT 				1
#define GPIO_MODE_ALTFN 			2
#define GPIO_MODE_ANALOG 			3
#define GPIO_MODE_IN_FE     		4  /*!< In input mode user usable interrupt mode as falling rising edge>*/
#define GPIO_MODE_IN_RE     		5
#define GPIO_MODE_IN_RFE    		6

/*
 * @GPIO_PIN_NUMBERS
 * GPIO pin numbers
 */
#define GPIO_PIN_0  				0
#define GPIO_PIN_1  				1
#define GPIO_PIN_2  				2
#define GPIO_PIN_3  				3
#define GPIO_PIN_4  				4
#define GPIO_PIN_5  				5
#define GPIO_PIN_6  				6
#define GPIO_PIN_7  				7
#define GPIO_PIN_8  				8
#define GPIO_PIN_9  				9
#define GPIO_PIN_10  				10
#define GPIO_PIN_11 				11
#define GPIO_PIN_12  				12
#define GPIO_PIN_13 				13
#define GPIO_PIN_14 				14
#define GPIO_PIN_15 				15

/*
 * @GPIO_OTYPE
 * GPIO pin output types
 */
#define GPIO_OUT_TYPE_PP   			0
#define GPIO_OUT_TYPE_OD   			1

/*
 * @GPIO_PIN_SPEED
 * GPIO pin possible output speeds
 */
#define GPIO_SPEED_LOW				0
#define GPIO_SPEED_MEDIUM			1
#define GPIO_SPEED_FAST				2
#define GPOI_SPEED_HIGH				3

/*
 * @GPIO_PULL_UP_PULL_DOWN
 * GPIO pin pull up AND pull down configuration macros
 */
#define GPIO_NO_PUPD   				0
#define GPIO_PIN_PU					1
#define GPIO_PIN_PD					2


void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnOrDi);
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Value);
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value);
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnOrDi);
void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority);
void GPIO_IRQHandling(uint8_t PinNumber);

#endif /* INC_STM32F407XX_GPIO_DRIVER_H_ */
