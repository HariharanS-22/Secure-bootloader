/*
 * bootloader.c
 *
 *  Created on: 16-Dec-2026
 *      Author: Hariharan
 */


#include "bootloader.h"
#include "sysTick.h"
#include "main.h"

typedef void (*pfunction)(void);

void JumpToApplication (void){
	uint32_t appStack;
	uint32_t appResetHandler;
	pfunction appEntry;

	appStack = *(volatile uint32_t *)APP1_START_ADDRESS;

	appResetHandler = *(volatile uint32_t *)(APP1_START_ADDRESS + 4);
	appEntry = (pfunction)appResetHandler;

	__disable_irq();
	
	SysTick->CTRL = 0;
	SysTick->LOAD = 0;
	SysTick->VAL = 0;
	
	__set_MSP(appStack);
	
	appEntry();

}
