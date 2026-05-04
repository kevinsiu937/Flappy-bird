#include "stm32f10x.h"
#include "FONT.H"
#include "gpio.h"
#include "usart.h"
#include "fsmc.h"
#include "interrupt.h"
#include "systick.h"
#include "timer.h"
#include "game.h"

int main(void)
{
    ps2_init();
    lcd_init();
    buzzer_init();
	DS0_init();
    show_cover_page();
    SysTick_Config(SystemCoreClock / 50);
    while(1) {
        if(tick_20ms) {
            tick_20ms = 0;
            update();
            render();
        }
    }
}