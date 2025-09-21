/*
 * stm32f407xx_rcc_driver.c
 *
 *  Created on: Sep 15, 2025
 *      Author: ekrem
 */

#include "stm32f407xx_rcc_driver.h"

uint16_t AHB_PreScaler[9] = {2,4,8,16,64,128,256,512};
uint16_t APB1_PreScaler[4] = {2,4,8,16};
uint16_t APB2_PreScaler[4] = {2,4,8,16};

uint32_t RCC_GetPLLOutputClock(void){
	return 0;
}

uint32_t RCC_GetPCLK1Value(void){
	uint32_t pclk1,SystemClk;

	uint8_t clcksrc,temp,ahbp,apb1p;

	clcksrc = ((RCC->CFGR >> 2) & 0x3); //we want know which clock we using fetch from cfgr mask the other bits SWS

	if(clcksrc == 0){
		SystemClk = 16000000; //hse 16mhz
	}else if(clcksrc == 1){
		SystemClk = 8000000; //hsi 8mhz
	}else if(clcksrc == 2){
		SystemClk = RCC_GetPLLOutputClock();
	}

	temp = ((RCC->CFGR >> 4) & 0xF); //we want to know prescaler HPRE

	//for ahb
	if(temp < 8){
		ahbp = 1;
	}else{
		ahbp = AHB_PreScaler[temp-8];
	}

	temp = ((RCC->CFGR >> 10) & 0x7); //we want to know prescaler PPRE1

	//for apb1
	if(temp < 4){
		apb1p = 1;
	}else{
		apb1p = APB1_PreScaler[temp-4];
	}

	pclk1 = (SystemClk / ahbp) / apb1p;  //check reference manual clock tree rcc

	return pclk1;
}

uint32_t RCC_GetPCLK2Value(void){
	uint32_t pclk2,SystemClk;

	uint8_t clcksrc,temp,ahbp,apb2p;

	clcksrc = ((RCC->CFGR >> 2) & 0x3); //we want know which clock we using fetch from cfgr mask the other bits SWS

	if(clcksrc == 0){
		SystemClk = 16000000; //hse 16mhz
	}else if(clcksrc == 1){
		SystemClk = 8000000; //hsi 8mhz
	}else if(clcksrc == 2){
		SystemClk = RCC_GetPLLOutputClock();
	}

	temp = ((RCC->CFGR >> 4) & 0xF); //we want to know prescaler HPRE

	//for ahb
	if(temp < 8){
		ahbp = 1;
	}else{
		ahbp = AHB_PreScaler[temp-8];
	}

	temp = ((RCC->CFGR >> 13) & 0x7); //we want to know prescaler PPRE2

	//for apb2
	if(temp < 4){
		apb2p = 1;
	}else{
		apb2p = APB2_PreScaler[temp-4];
	}

	pclk2 = (SystemClk / ahbp) / apb2p;  //check reference manual clock tree rcc

	return pclk2;
}


