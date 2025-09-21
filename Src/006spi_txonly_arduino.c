/*
 * 006spi_txonly_arduino.c
 *
 *  Created on: Aug 14, 2025
 *      Author: ekrem
 */

#include "stm32f407xx.h"
#include <string.h>

/*
 * check the stm32f407vg.pdf alternate function mapping
 * PB15 --> SPI2_MOSI
 * PB14 --> SPI2_MISO
 * PB13 --> SPI2_SCLK
 * PB12 --> SPI2_NSS
 *
 * Alternate function mode : 5
 */
void delay(){
	for(int i = 0; i < 200 ; i++);
}

void SPI2_GPIOInits(void){
	GPIO_Handle_t SPIPins;

	memset(&SPIPins,0,sizeof(SPIPins));

	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;
	SPIPins.GPIO_PinConfig.GPIO_PinOpType = GPIO_OUT_TYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	//NSS
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_12;
	GPIO_Init(&SPIPins);

	//SCK
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_13;
	GPIO_Init(&SPIPins);

	//MISO
	//SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_14;
	//GPIO_Init(&SPIPins);

	//MOSI
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_15;
	GPIO_Init(&SPIPins);
}

void GPIO_ButtonInit(){
	GPIO_Handle_t gpioBtn;

	gpioBtn.pGPIOx = GPIOA;
	gpioBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	gpioBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_0;
	gpioBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD; //look at the plugged device resistor schema
	gpioBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_LOW;

	GPIO_Init(&gpioBtn);
}

void SPI2_Inits(){
	SPI_Handle_t SPI2Handle;

	memset(&SPI2Handle,0,sizeof(SPI2Handle));

	SPI2Handle.pSPIx = SPI2;
	SPI2Handle.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPI2Handle.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2Handle.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV2;
	SPI2Handle.SPIConfig.SPI_DFF = SPI_DFF_8BITS;
	SPI2Handle.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;
	SPI2Handle.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;
	SPI2Handle.SPIConfig.SPI_SSM = SPI_SSM_DI;// hardware slave
	//SPI2Handle.SPIConfig.SPI_SSI = SPI_SSI_EN; //check 144-147 png avoid MODF error

	SPI_Init(&SPI2Handle);
}

int main(){

	char user_data[] = "Hello world\n";

	//this function initialize GPIO pins for SPI2
	SPI2_GPIOInits();

	GPIO_ButtonInit();

	SPI2_Inits();

	SPI_SSOEConfig(SPI2, ENABLE);

	while(1){
		while(!(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_0)));
		delay();

		SPI_SPEBitControl(SPI2, ENABLE);

		//first send length info
		uint8_t data_len = strlen(user_data);
		SPI_SendData(SPI2, &data_len, 1); //arduino expect 1 byte

		SPI_SendData(SPI2, (uint8_t*) user_data, strlen(user_data));

		//confirm SPI is not busy
		while(SPI2->SR & SPI_BUSY_FLAG);

		SPI_SPEBitControl(SPI2, DISABLE);

	}
}
