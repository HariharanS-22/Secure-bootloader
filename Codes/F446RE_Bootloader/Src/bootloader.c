/*
 * bootloader.c
 *
 *  Created on: 16-Dec-2026
 *      Author: Hariharan
 */


#include "bootloader.h"
#include "sysTick.h"
#include "main.h"
#include "app_header.h"

typedef void (*pfunction)(void);

uint32_t crc32_Calculate(const uint8_t *data, uint32_t length)
{
    uint32_t crc = 0xFFFFFFFF;

    for (uint32_t i = 0; i < length; i++)
    {
        crc ^= data[i];
        for (uint8_t bit = 0; bit < 8; bit++)
        {
            if (crc & 1)
                crc = (crc >> 1) ^ 0xEDB88320;
            else
                crc >>= 1;
        }
    }
    return ~crc;
}

uint8_t getAppSlot(void){
	app_header_t app1 = *(volatile app_header_t *) APP1_HEADER_ADDRESS;
	app_header_t app2 = *(volatile app_header_t *) APP2_HEADER_ADDRESS;

	if(!app1.successFlag)
		return 2;

	if(!app2.successFlag)
		return 1;

	uint32_t app1_crc = crc32_Calculate((uint8_t *)APP1_START_ADDRESS, app1.size);
	uint32_t app2_crc = crc32_Calculate((uint8_t *)APP2_START_ADDRESS, app2.size);

	if((app1.crc != app1_crc) && (app2.crc == app2_crc))
		return 2;
	else if((app1.crc == app1_crc) && (app2.crc != app2_crc))
		return 1;

	return (app1.version > app2.version)?1:2;
}

void JumpToApplication (void){
	uint32_t appStack;
	uint32_t appResetHandler;
	pfunction appEntry;

	uint8_t getApp = getAppSlot();

	appStack = *(volatile uint32_t *) ((getApp == 1)? APP1_START_ADDRESS : APP2_START_ADDRESS);
	appResetHandler = *(volatile uint32_t *) ((getApp == 1)? APP1_START_ADDRESS + 4 : APP2_START_ADDRESS + 4);

	appEntry = (pfunction)appResetHandler;

	__disable_irq();
	
	SysTick->CTRL = 0;
	SysTick->LOAD = 0;
	SysTick->VAL = 0;
	
	__set_MSP(appStack);
	
	appEntry();
}


