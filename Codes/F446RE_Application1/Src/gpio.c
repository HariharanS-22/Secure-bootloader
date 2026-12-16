/*
 * gpio.c
 *
 *  Created on: 17-Dec-2026
 *      Author: Hariharan
 */


#include "gpio.h"

//Output driver
void led_init(void){
    RCC->AHB1ENR |= (1U<<0);

    GPIOA->MODER |= (1U<<10);
    GPIOA->MODER &= ~(1U<<11);
}

void led_on(void){
    GPIOA->BSRR |= (1U<<5);
}

void led_off(void){
    GPIOA->BSRR |= (1U<<21);
}

void led_toggle(void){
	GPIOA->ODR ^= (1U << 5);
}
