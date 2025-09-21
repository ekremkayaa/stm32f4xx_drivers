/*
 * 010i2c_master_rx_testing.c
 *
 *  Created on: Sep 7, 2025
 *      Author: ekrem
 */
#include<stdio.h>
#include<string.h>
#include "stm32f407xx.h"

#define SLAVE_ADDR  	0x68
#define MY_ADDR			0x61

I2C_Handle_t I2C1Handle;

void delay(void){
	for(uint32_t i = 0; i < 500000/2; i++);
}

/*
 * PB6 -> SCL
 * PB7 -> SDA
 */

void I2C1_GPIOInits(void){
	GPIO_Handle_t I2CPins;

	I2CPins.pGPIOx = GPIOB;
	I2CPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	I2CPins.GPIO_PinConfig.GPIO_PinOpType = GPIO_OUT_TYPE_OD; //pinoutputype must be open drain in i2c
	I2CPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
	I2CPins.GPIO_PinConfig.GPIO_PinAltFunMode = 4;
	I2CPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	//SCL
	I2CPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_6;
	GPIO_Init(&I2CPins);

	//SDA
	I2CPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_7;
	GPIO_Init(&I2CPins);
}

void I2C1_Inits(void){
	I2C1Handle.pI2Cx = I2C1;
	I2C1Handle.I2C_Config.I2C_AckControl = I2C_ACK_ENABLE;
	I2C1Handle.I2C_Config.I2C_DeviceAddress = 0x61; //STM32 is master unnecessary this field and check UM10204.pdf Reserved addresses table
	I2C1Handle.I2C_Config.I2C_SCLSpeed = I2C_SCL_SPEED_SM;
	I2C1Handle.I2C_Config.I2C_FMDutyCycle = I2C_FM_DUTY_2; //we use standard mode this field needs for fast mode

	I2C_Init(&I2C1Handle);
}

void GPIO_ButtonInit(void)
{
	GPIO_Handle_t GPIOBtn;

	//this is btn gpio configuration
	GPIOBtn.pGPIOx = GPIOA;
	GPIOBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_0;
	GPIOBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	GPIOBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GPIOBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_Init(&GPIOBtn);
}

extern void initialise_monitor_handles();

int main(void){
	initialise_monitor_handles();

	uint8_t command_code;
	uint8_t rcvBfr[32];
	uint8_t len;

	I2C1_GPIOInits();

	I2C1_Inits();

	GPIO_ButtonInit();

	I2C_PeripheralControl(I2C1, ENABLE);
	//ack=1 after the pe=1
	I2C_ManageAcking(I2C1, I2C_ACK_ENABLE);
	while(1){
		//wait till button is pressed
		while(!GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_0));
		delay();
		command_code = 0x51;
		//send command_code to the slave for get the length of message
		I2C_MasterSendData(&I2C1Handle,&command_code,1,SLAVE_ADDR,I2C_ENABLE_SR);
		I2C_MasterReceiveData(&I2C1Handle, &len, 1, SLAVE_ADDR, I2C_ENABLE_SR);
		//send command_code to the slave for get the message
		command_code = 0x52;
		I2C_MasterSendData(&I2C1Handle, &command_code, 1, SLAVE_ADDR, I2C_ENABLE_SR);
		//and get the message
		I2C_MasterReceiveData(&I2C1Handle, rcvBfr, len, SLAVE_ADDR, I2C_DISABLE_SR);
		//we add the null character to the last because semihosting accept only this
		rcvBfr[len+1] = '\0';
		printf("%s",rcvBfr);
	}
}
