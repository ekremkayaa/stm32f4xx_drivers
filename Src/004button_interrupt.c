/*
 * button_interrupt.c
 *
 *  Created on: Aug 8, 2025
 *      Author: ekrem
 */

#include "stm32f407xx.h"

void delay(){
	for(int i = 0; i < 50000; i++);
}

int main(void){

	GPIO_PeriClockControl(GPIOD, ENABLE);

	GPIO_Handle_t gpioBtn;
	GPIO_Handle_t gpioLed;

	//clear the all variable because avoid garbage values for we do not change attributes
	memset(&gpioBtn,0,sizeof(gpioBtn));
	memset(&gpioLed,0,sizeof(gpioLed));

	gpioLed.pGPIOx = GPIOD;
	gpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	gpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_13;
	gpioLed.GPIO_PinConfig.GPIO_PinOpType = GPIO_OUT_TYPE_PP;
	gpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	gpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;


	GPIO_Init(&gpioLed);


	gpioBtn.pGPIOx = GPIOA;
	gpioBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN_RE;
	gpioBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_0;
	gpioBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD; //look at the plugged device resistor schema
	gpioBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	GPIO_Init(&gpioBtn);
	GPIO_PeriClockControl(GPIOA, ENABLE);


	//IRQ implement
	GPIO_IRQPriorityConfig(IRQ_NO_EXTI0, 15);
	GPIO_IRQInterruptConfig(IRQ_NO_EXTI0, ENABLE);

	while(1);
}

void EXTI0_IRQHandler(void){
	GPIO_IRQHandling(GPIO_PIN_0);  //clear the pending event from exti line
	GPIO_ToggleOutputPin(GPIOD, GPIO_PIN_13);
}
