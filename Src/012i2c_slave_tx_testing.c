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
#define MY_ADDR			SLAVE_ADDR

I2C_Handle_t I2C1Handle;

uint8_t tx_buf[32] = "Stm32 slave mode testing";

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
	I2C1Handle.I2C_Config.I2C_DeviceAddress = MY_ADDR; //STM32 is master unnecessary this field and check UM10204.pdf Reserved addresses table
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

int main(void){
	I2C1_GPIOInits();

	I2C1_Inits();

	I2C_IRQInterruptConfig(IRQ_NO_I2C1_EV, ENABLE);
	I2C_IRQInterruptConfig(IRQ_NO_I2C1_ER, ENABLE);

	/*
	 *So, now after that in the main code so you can see that we are actually enabling IRQs here, but we
	 *are not enabling interrupt control bits in the I2C CR2 register.So, that is important.
	 *So, without enabling those interrupt control bits interrupt will not be generated for I2C events or I2C errors.
	 *So, what it does is actually it actually enables the interrupt control bits in the CR2 register
	 */
	I2C_SlaveEnableDisableCallbackEvents(I2C1,ENABLE);

	GPIO_ButtonInit();

	I2C_PeripheralControl(I2C1, ENABLE);
	//ack=1 after the pe=1
	I2C_ManageAcking(I2C1, I2C_ACK_ENABLE);
	while(1);
}

void I2C1_EV_IRQHandler(void){
	I2C_EV_IRQHandling(&I2C1Handle);
}

void I2C1_ER_IRQHandler(void){
	I2C_ER_IRQHandling(&I2C1Handle);
}

void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle,uint8_t AppEv){
	static uint8_t commandCode = 0;
	static uint8_t cnt = 0;
	if(AppEv == I2C_EV_DATA_RCV){
		//data is waiting for the slave read. slave has to read it
		commandCode = I2C_SlaveReceiveData(pI2CHandle->pI2Cx);
	}else if(AppEv == I2C_EV_DATA_REQ){
		//master wants some data, slave has to send it
		if(commandCode == 0x51){
			//send the length information to the master
			I2C_SlaveSendData(pI2CHandle->pI2Cx, strlen((char*)tx_buf));
		}else if(commandCode == 0x52){
			//send the context of text
			I2C_SlaveSendData(pI2CHandle->pI2Cx, tx_buf[cnt++]);
		}
	}else if(AppEv == I2C_ERROR_AF){
		//this happens only druing slave tx
		//master has sent the nack. slave should understand that master doesnt need more data
		commandCode = 0xff;
		cnt = 0;

	}else if(AppEv == I2C_EV_STOP){
		//this happens only druing slave reception
		//master has ended the I2C communication with the slave

	}

}
