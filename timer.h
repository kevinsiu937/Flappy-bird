#ifndef TIMER_H
#define TIMER_H

#include "stm32f10x.h"

typedef struct {
    int freq;
    int dur_ms;
} Note;

void delay_ms(uint32_t ms)
{
    for(volatile uint32_t i = 0; i < ms * (SystemCoreClock / 10000); i++) {} // Approximate delay
}
void delay_us(uint32_t us)
{
    for(volatile uint32_t i = 0; i < us * (SystemCoreClock / 10000000); i++) {} // Approximate delay
}
void play_tone(int freq, int dur_ms) {
    if (freq == 0) {
        delay_ms(dur_ms);
        return;
    }
    uint32_t period_us = 1000000 / freq;
    uint32_t cycles = (dur_ms * 1000) / period_us;
    for (uint32_t i = 0; i < cycles; i++) {
        GPIOB->BSRR = (1 << 8);
        delay_us(period_us / 2);
        GPIOB->BRR = (1 << 8);
        delay_us(period_us / 2);
    }
}
void play_hurt_sound(void)
{
    GPIOB->BSRR = (1 << 8); // high = sound
    for(volatile int i = 0; i < 1000000; i++); // short delay
    GPIOB->BRR = (1 << 8); // low = off
}
void play_gameover_sound(void) {
    Note notes[] = {
        {987, 50}, // B5
        {1318, 50}, // E6
        {880, 50}, // A5
        {698, 50}, // F5
        {659, 50}, // E5
        {523, 100} // C5
    };
    int num_notes = sizeof(notes) / sizeof(Note);
    for (int i = 0; i < num_notes; i++) {
        play_tone(notes[i].freq, notes[i].dur_ms);
    }
}

#endif