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

uint8_t rxCmplt = RESET;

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

	I2C_IRQInterruptConfig(IRQ_NO_I2C1_EV, ENABLE);
	I2C_IRQInterruptConfig(IRQ_NO_I2C1_ER, ENABLE);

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
		while(I2C_MasterSendDataIT(&I2C1Handle,&command_code,1,SLAVE_ADDR,I2C_ENABLE_SR) != I2C_READY);
		while(I2C_MasterReceiveDataIT(&I2C1Handle, &len, 1, SLAVE_ADDR, I2C_ENABLE_SR) != I2C_READY);
		//send command_code to the slave for get the message
		command_code = 0x52;
		while(I2C_MasterSendDataIT(&I2C1Handle,&command_code,1,SLAVE_ADDR,I2C_ENABLE_SR) != I2C_READY);
		//and get the message
		while(I2C_MasterReceiveDataIT(&I2C1Handle, &len, 1, SLAVE_ADDR, I2C_ENABLE_SR) != I2C_READY);

		//rxCmplt = RESET; //this function set the rxCmplt we do not want to before 104th line code
		//while(rxCmplt != SET);
		//we add the null character to the last because semihosting accept only this
		rcvBfr[len+1] = '\0';
		printf("%s",rcvBfr);

		//rxCmplt = RESET;
	}
}

void I2C1_EV_IRQHandler(void){
	I2C_EV_IRQHandling(&I2C1Handle);
}

void I2C1_ER_IRQHandler(void){
	I2C_ER_IRQHandling(&I2C1Handle);
}

void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle,uint8_t AppEv){
    if(AppEv == I2C_EV_TX_CMPLT)
    {
   	 printf("Tx is completed\n");
    }else if (AppEv == I2C_EV_RX_CMPLT)
    {
   	 printf("Rx is completed\n");
   	 //rxCmplt = SET;
    }else if (AppEv == I2C_ERROR_AF)
    {
   	 printf("Error : Ack failure\n");
   	 //in master ack failure happens when slave fails to send ack for the byte
   	 //sent from the master.
   	 I2C_CloseSendData(pI2CHandle);

   	 //generate the stop condition to release the bus
   	 I2C_GenerateStopCondition(I2C1);

   	 //Hang in infinite loop
   	 while(1);
    }else if (AppEv == I2C_EV_STOP){
    	printf("Slave sent stop");
    }else if (AppEv == I2C_ERROR_BERR){
    	printf("bus error");
    }else if (AppEv == I2C_ERROR_ARLO){
    	printf("arbitration lost error");
    }else if (AppEv == I2C_SR1_OVR){
    	printf("Overrun/underrun error");
    }else if (AppEv == I2C_SR1_TIMEOUT){
    	printf("Time out error");
    }
}
