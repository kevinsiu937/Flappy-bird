#ifndef GPIO_H
#define GPIO_H

#include "stm32f10x.h"

#define max(a,b) ((a) > (b) ? (a) : (b))
#define min(a,b) ((a) < (b) ? (a) : (b))

void buzzer_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    GPIOB->CRH = (GPIOB->CRH & ~0x0000000F) | 0x00000003; // PB8 GPIO output PP 50MHz
}

void DS0_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN; // Enable GPIOB clock
    GPIOB->CRL = (GPIOB->CRL & ~0x00F00000) | 0x00300000; // PB5 output PP 50MHz
    GPIOB->BSRR = (1 << 5); // Turn off DS0 initially (High = Off)
}

void DS0_on(void)
{
    GPIOB->BRR = (1 << 5); // Low = LED on
}

void DS0_off(void)
{
    GPIOB->BSRR = (1 << 5); // High = LED off
}

#endif