/*
 * 003external.c
 *
 *  Created on: Aug 6, 2025
 *      Author: ekrem
 */

#include "stm32f407xx.h"

void delay(){
	for(int i = 0; i < 50000; i++);
}

int main(void){

	GPIO_Handle_t gpioBtn;
	GPIO_Handle_t gpioLed;

	GPIO_PeriClockControl(GPIOA, ENABLE);
	GPIO_PeriClockControl(GPIOB, ENABLE);

	gpioLed.pGPIOx = GPIOA;
	gpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	gpioLed.GPIO_PinConfig.GPIO_PinOpType = GPIO_OUT_TYPE_PP;
	gpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	gpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_10;
	gpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_Init(&gpioLed);

	gpioBtn.pGPIOx = GPIOB;
	gpioBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	gpioBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_12;
	gpioBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU; //look at the plugged device resistor schema
	gpioBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	GPIO_Init(&gpioBtn);

	while(1){
		if(!(GPIO_ReadFromInputPin(GPIOB, GPIO_PIN_12))){
			delay();
			GPIO_ToggleOutputPin(GPIOA, GPIO_PIN_10);
		}
	}


}





