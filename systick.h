#ifndef SYSTICK_H
#define SYSTICK_H

#include "stm32f10x.h"

volatile uint8_t tick_20ms = 0;

void SysTick_Handler(void) { tick_20ms = 1; }

#endif