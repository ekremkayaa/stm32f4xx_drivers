/*
 * 005spi_tx_testing.c
 *
 *  Created on: Aug 13, 2025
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
	//SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	//SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_12;
	//GPIO_Init(&SPIPins);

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

void SPI2_Inits(){
	SPI_Handle_t SPI2Handle;

	memset(&SPI2Handle,0,sizeof(SPI2Handle));

	SPI2Handle.pSPIx = SPI2;
	SPI2Handle.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPI2Handle.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2Handle.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV2;//Generates 8 mhz clk
	SPI2Handle.SPIConfig.SPI_DFF = SPI_DFF_8BITS;
	SPI2Handle.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;
	SPI2Handle.SPIConfig.SPI_CPOL = SPI_CPOL_HIGH;
	SPI2Handle.SPIConfig.SPI_SSM = SPI_SSM_EN;
	SPI2Handle.SPIConfig.SPI_SSI = SPI_SSI_EN; //check 144-147 png avoid MODF error

	SPI_Init(&SPI2Handle);
}

int main(){

	char user_data[] = "Hello world";

	//this function initialize GPIO pins for SPI2
	SPI2_GPIOInits();

	SPI2_Inits();

	//SPI_SSOEConfig(SPI2, ENABLE);

	/*
	 * So, when you enable the SPI peripheral, the SPI peripheral will be busy in data communication.
	 * So, in that case, the SPI peripheral will not accept any changes you make to the control registers.
	 * So, all the control register configurations is better and recommended to do while the SPI peripheral is disabled.
	 * So, the SPI peripheral is by default disabled.
	 */

	//while( SPI_GetFlagStatus(SPI2,SPI_BUSY_FLAG) );

	while(1){
		SPI_SPEBitControl(SPI2, ENABLE);

		SPI_SendData(SPI2, (uint8_t*) user_data, strlen(user_data));

		//SPI_SPEBitControl(SPI2, DISABLE);
	}
}
