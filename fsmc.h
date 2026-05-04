#ifndef FSMC_H
#define FSMC_H

#include "stm32f10x.h"

typedef struct {
    volatile uint16_t LCD_REG;
    volatile uint16_t LCD_RAM;
} LCD_TypeDef;
#define LCD_BASE ((uint32_t)(0x6C000000 | 0x000007FE))
#define LCD ((LCD_TypeDef *)LCD_BASE)
#define c_black 0x0000
#define c_white 0xFFFF
#define c_red 0xF800
#define c_green 0x07E0
#define c_yellow 0xFFE0
#define c_cyan 0x07FF
#define c_brown 0x8200
#define c_gray 0x8410
#define c_blue 0x001F
#define c_orange 0xFD20
#define c_darkgray 0x4208
#define c_gold 0xFEA0
#define c_cloud 0xEFFF // light cyan white
#define W 240
#define H 320

void lcd_cmd(uint16_t c) { LCD->LCD_REG = c; }
void lcd_data(uint16_t d) { LCD->LCD_RAM = d; }
void lcd_drawDot(uint16_t x, uint16_t y, uint16_t color)
{
    lcd_cmd(0x2A);
    lcd_data(x>>8);
    lcd_data(x & 0xFF);
    lcd_data((x)>>8);
    lcd_data((x) & 0xFF);
    lcd_cmd(0x2B);
    lcd_data(y>>8);
    lcd_data(y & 0xFF);
    lcd_data((y)>>8);
    lcd_data((y) & 0xFF);
    lcd_cmd(0x2C);
    lcd_data(color);
}
void lcd_fill(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t col)
{
    if(x >= W || y >= H) return;
    if(x + w > W) w = W - x;
    if(y + h > H) h = H - y;
    lcd_cmd(0x2A);
    lcd_data(x>>8);
    lcd_data(x);
    lcd_data((x+w-1)>>8);
    lcd_data(x+w-1);
    lcd_cmd(0x2B);
    lcd_data(y>>8);
    lcd_data(y);
    lcd_data((y+h-1)>>8);
    lcd_data(y+h-1);
    lcd_cmd(0x2C);
    uint32_t n = (uint32_t)w * h;
    while(n--) lcd_data(col);
}
void lcd_fill_pattern(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const uint16_t *pattern, uint16_t pattern_w, uint16_t pattern_h, int offset_x)
{
    if(x >= W || y >= H) return;
    if(x + w > W) w = W - x;
    if(y + h > H) h = H - y;
    lcd_cmd(0x2A);
    lcd_data(x>>8);
    lcd_data(x);
    lcd_data((x+w-1)>>8);
    lcd_data(x+w-1);
    lcd_cmd(0x2B);
    lcd_data(y>>8);
    lcd_data(y);
    lcd_data((y+h-1)>>8);
    lcd_data(y+h-1);
    lcd_cmd(0x2C);
    for(uint16_t py=0; py<h; py++){
        uint16_t pat_y = py % pattern_h;
        for(uint16_t px=0; px<w; px++){
            uint16_t pat_x = (px + offset_x) % pattern_w;
            lcd_data(pattern[pat_y * pattern_w + pat_x]);
        }
    }
}
void lcd_showChar(uint16_t x, uint16_t y, uint8_t ascii, uint16_t color)
{
    uint8_t i, b, temp1, temp2;
    uint16_t tempX, tempY;
    if (ascii < 32 || ascii > 127) return;
    ascii -= 32;
    tempX = x + 7;
    for (i = 14; i >= 0 && i <= 14; i -= 2)
    {
        temp1 = asc2_1608[ascii][i];
        temp2 = asc2_1608[ascii][i + 1];
        tempY = y + 15;
   
        for (b = 0; b < 8; b++)
        {
            if ((temp1 & 0x80) != 0) lcd_drawDot(tempX, tempY - 8, color);
            if ((temp2 & 0x80) != 0) lcd_drawDot(tempX, tempY, color);
            temp1 <<= 1;
            temp2 <<= 1;
            tempY++;
        }
        tempX++;
    }
}
void lcd_showString(uint16_t x, uint16_t y, uint8_t *str, uint16_t color)
{
    uint16_t start_x = x;
    uint16_t len = 0;
    uint8_t *p = str;
    while (*p != '\0') {
        if (*p >= 32 && *p <= 127) len++;
        p++;
    }
    start_x += len * 8;
    while (*str != '\0') {
        if (*str >= 32 && *str <= 127) {
            start_x -= 8;
            lcd_showChar(start_x, y, *str, color);
        }
        str++;
    }
}
void lcd_showStringLarge(uint16_t x, uint16_t y, uint8_t *str, uint16_t color)
{
    uint16_t start_x = x;
    uint16_t len = 0;
    uint8_t i, b, temp1, temp2;
    uint16_t tempX, tempY;
    uint8_t *p = str;
    while (*p != '\0') {
        if (*p >= 32 && *p <= 127) len++;
        p++;
    }
    start_x += len * 16;
    while (*str != '\0') {
        if (*str >= 32 && *str <= 127) {
            start_x -= 16;
            uint8_t ascii = *str - 32;
       
            tempX = start_x + 14;
       
            for (i = 14; i >= 0 && i <= 14; i -= 2)
            {
                temp1 = asc2_1608[ascii][i];
                temp2 = asc2_1608[ascii][i + 1];
                tempY = y + 30;
           
                for (b = 0; b < 8; b++)
                {
                    if ((temp1 & 0x80) != 0) {
                        lcd_fill(tempX, tempY - 16, 2, 2, color);
                    }
                    if ((temp2 & 0x80) != 0) {
                        lcd_fill(tempX, tempY, 2, 2, color);
                    }
                    temp1 <<= 1;
                    temp2 <<= 1;
                    tempY += 2;
                }
                tempX += 2;
            }
        }
        str++;
    }
}
void lcd_showNumber(uint16_t x, uint16_t y, int num, uint16_t color)
{
    uint8_t s[12];
    int idx = 0;
    if (num < 0) {
        s[idx++] = '-';
        num = -num;
    }
    if (num == 0) {
        s[idx++] = '0';
    } else {
        uint8_t rev[10];
        int n = 0;
        while (num > 0) {
            rev[n++] = (num % 10) + '0';
            num /= 10;
        }
        for (int i = n - 1; i >= 0; i--) {
            s[idx++] = rev[i];
        }
    }
    s[idx] = '\0';
    lcd_showString(x, y, s, color);
}
void lcd_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN|RCC_APB2ENR_IOPBEN|RCC_APB2ENR_IOPCEN|
                    RCC_APB2ENR_IOPDEN|RCC_APB2ENR_IOPEEN|RCC_APB2ENR_IOPGEN;
    RCC->AHBENR |= RCC_AHBENR_FSMCEN;
    GPIOB->CRL = (GPIOB->CRL & ~0xF) | 0x3;
    GPIOB->BSRR = 1;
    GPIOD->CRL = 0x00BB00BB;
    GPIOD->CRH = 0xBB000BBB;
    GPIOE->CRL = 0xB0000000;
    GPIOE->CRH = 0xBBBBBBBB;
    GPIOG->CRL = 0x0000000B;
    GPIOG->CRH = (GPIOG->CRH&0xFFF0FFFF)|0x000B0000;
    FSMC_Bank1->BTCR[6] = 0x00001015;
    FSMC_Bank1->BTCR[7] = 0x00000303;
    for(volatile int i=0;i<500000;i++);
    lcd_cmd(0x01);
    for(volatile int i=0;i<150000;i++);
    lcd_cmd(0x11);
    for(volatile int i=0;i<150000;i++);
    lcd_cmd(0x36);
    lcd_data(0x08);
    lcd_cmd(0x3A);
    lcd_data(0x55);
    lcd_cmd(0x29);
}

#endif