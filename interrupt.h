#ifndef INTERRUPT_H
#define INTERRUPT_H

#include "stm32f10x.h"

volatile uint8_t ps2_byte = 0, ps2_bits = 0, extended = 0;
volatile uint8_t jump_now = 0, start_now = 0, pause_now = 0;
volatile uint8_t menu_now = 0;

void EXTI15_10_IRQHandler(void)
{
    if (EXTI->PR & (1<<11)) {
        EXTI->PR = (1<<11);
        for(volatile int i=0; i<10; i++);
        if (ps2_bits == 0) {
            if (GPIOC->IDR & (1<<10)) { ps2_bits = 0; return; }
        }
        else if (ps2_bits >= 1 && ps2_bits <= 8) {
            if (GPIOC->IDR & (1<<10)) ps2_byte |= (1 << (ps2_bits-1));
        }
        else if (ps2_bits == 9) {
            if (ps2_byte == 0xF0) extended = 1;
            else if (ps2_byte == 0xE0) extended = 2;
            else {
                if (extended == 1) {
                    extended = 0;
                    if (ps2_byte == 0x70) jump_now = 0;
                    if (ps2_byte == 0x72) start_now = 0;
                    if (ps2_byte == 0x7A) menu_now = 0;
                } else {
                    if (extended == 2) extended = 0;
                    if (ps2_byte == 0x70) jump_now = 1;
                    if (ps2_byte == 0x72) start_now = 1;
                    if (ps2_byte == 0x7A) menu_now = 1;
                }
                ps2_byte = 0;
            }
        }
        ps2_bits++;
        if (ps2_bits > 10) { ps2_bits = 0; ps2_byte = 0; extended = 0; }
    }
}
void ps2_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN | RCC_APB2ENR_IOPCEN;
    GPIOC->CRH &= 0xFFFF00FF;
    GPIOC->CRH |= 0x00004400;
    AFIO->EXTICR[2] = 0x00002000;
    EXTI->IMR |= (1<<11);
    EXTI->FTSR |= (1<<11);
    NVIC_EnableIRQ(EXTI15_10_IRQn);
}

#endif