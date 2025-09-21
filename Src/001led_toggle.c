/*
 * 001led_toggle.c
 *
 *  Created on: Aug 6, 2025
 *      Author: ekrem
 */

#include "stm32f407xx.h"

void delay(){
	for(int i = 0; i < 5000000; i++);
}

int main(void){

	GPIO_PeriClockControl(GPIOD, ENABLE);

	GPIO_Handle_t gpioLed;

	gpioLed.pGPIOx = GPIOD;
	gpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	gpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_15;
	//gpioLed.GPIO_PinConfig.GPIO_PinOpType = GPIO_OUT_TYPE_OD;
	//gpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
	gpioLed.GPIO_PinConfig.GPIO_PinOpType = GPIO_OUT_TYPE_PP;
	gpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	gpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	GPIO_Init(&gpioLed);

	while(1){
		GPIO_WriteToOutputPin(GPIOD, GPIO_PIN_15, ENABLE);
		//delay();
	}
}
