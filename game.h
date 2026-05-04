#ifndef GAME_H
#define GAME_H

#include "stm32f10x.h"
#include "fsmc.h"     // For LCD functions
#include "timer.h"    // For delays and sounds
#include "gpio.h"     // For DS0 LED control

// ==================== BIRD SPRITE DATA (16x16 from Piskel, recolored to yellow) ====================
static const uint32_t bird_sprite[256] = {
0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
0xfffbfbfb, 0x00000000, 0x00000000, 0xff000000, 0xff000000, 0xffffe03b, 0xffffe03b, 0xff000000, 0xffffffff, 0xffffffff, 0xffffffff, 0xff000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0xff000000, 0xffffe03b, 0xffffe03b, 0xfffffdee, 0xff000000, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xff000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0xff000000, 0xffffe03b, 0xfffffdee, 0xfffffdee, 0xfffffdee, 0xff000000, 0xffffffff, 0xffffffff, 0xff000000, 0xffffffff, 0xffffffff, 0xff000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0xff000000, 0xfffffdee, 0xfffffdee, 0xfffffdee, 0xfffffdee, 0xfffffdee, 0xff000000, 0xffffffff, 0xff000000, 0xffffffff, 0xffffffff, 0xff000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xfffffdee, 0xfffffdee, 0xfffffdee, 0xff000000, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xff000000, 0x00000000, 0x00000000,
0xff000000, 0xfffbfbfb, 0xfffbfbfb, 0xfffbfbfb, 0xfffbfbfb, 0xff000000, 0xfffffdee, 0xfffffdee, 0xfffffdee, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0x00000000,
0xff000000, 0xfffbfbfb, 0xfffbfbfb, 0xfffbfbfb, 0xfffbfbfb, 0xff000000, 0xfffffdee, 0xfffffdee, 0xff000000, 0xffffe03b, 0xffffe03b, 0xffffe03b, 0xffffe03b, 0xfff57f17, 0xff000000, 0x00000000,
0x00000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xffffe03b, 0xffffe03b, 0xff000000, 0xffffe03b, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000,
0x00000000, 0x00000000, 0xff000000, 0xffffe03b, 0xffffe03b, 0xffffe03b, 0xffffe03b, 0xffffe03b, 0xff000000, 0xffffe03b, 0xffffe03b, 0xffffe03b, 0xffffe03b, 0xff000000, 0xff000000, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0xff000000, 0xffffe03b, 0xffffe03b, 0xffffe03b, 0xffffe03b, 0xffffe03b, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
};

static const uint16_t pipe_body_pattern[52] = {
0x3c13, 0x4434, 0x4454, 0x4475, 0x4496, 0x4cb6, 0x4cf7, 0x4d17, 0x4d37, 0x4d58, 0x5578, 0x5599, 0x55b9, 0x55ba, 0x55da, 0x5dfa, 0x5e1b, 0x5e1b, 0x5e3b, 0x5e3b, 0x5e5c, 0x5e5c, 0x5e5c, 0x5e7c, 0x5e7c, 0x5e7c, 0x5e7c, 0x5e7c, 0x5e7c, 0x5e5c, 0x5e5c, 0x5e5c, 0x5e3b, 0x5e3b, 0x5e1b, 0x5e1b, 0x5dfa, 0x55da, 0x55ba, 0x55b9, 0x5599, 0x5578, 0x4d58, 0x4d37, 0x4d17, 0x4cf7, 0x4cb6, 0x4496, 0x4475, 0x4454, 0x4434, 0x3c13
};

static const uint16_t pipe_cap_pattern[52] = {
0x5aaa, 0x5aaa, 0x5aaa, 0x5aaa, 0x5aaa, 0x5aaa, 0x8c93, 0x94b4, 0x94f5, 0x9d16, 0x9d57, 0xa578, 0xad99, 0xadda, 0xb5fa, 0xb61b, 0xbe3c, 0xbe5c, 0xbe7d, 0xc69d, 0xc69e, 0xc6be, 0xcedf, 0xcedf, 0xcedf, 0xcedf, 0xcedf, 0xcedf, 0xcedf, 0xcedf, 0xc6be, 0xc69e, 0xc69d, 0xbe7d, 0xbe5c, 0xbe3c, 0xb61b, 0xb5fa, 0xadda, 0xad99, 0xa578, 0x9d57, 0x9d16, 0x94f5, 0x94b4, 0x8c93, 0x7210, 0x7210, 0x7210, 0x7210, 0x7211, 0x7211
};

// Lava pattern for ground texture (simple red/orange gradient with black spots)
static const uint16_t lava_pattern[18] = {
0xF800, 0xF800, 0xFD20, 0xFFE0, 0xFD20, 0xF800, 0x0000, 0xF800, 0xFD20, 0xFFE0, 0xFD20, 0xF800, 0x0000, 0xF800, 0xFD20, 0xF800, 0xF800, 0x0000
};

#define BIRD_X 60
#define BS 17
#define PIPE_W 52
#define PIPE_GAP 130
#define GROUND_H 40
#define MOVE_SPEED 2
#define TOP_MIN 40
#define TOP_MAX (H - GROUND_H - PIPE_GAP - 60)
#define ITEM_SIZE 12
#define NUM_CLOUDS 5

// ==================== GAME STATES ====================
#define STATE_COVER 0
#define STATE_PLAYING 1
#define STATE_PAUSED 2
#define STATE_DYING 3
#define STATE_FADE 4
#define STATE_ENDING 5

typedef struct { int y, y_old, v; } Bird;
typedef struct { int x, x_old, h, h_old; uint8_t scored; } Pipe;
typedef struct { int x, x_old, y; uint8_t collected; } Coin;
typedef struct { int x, x_old, y; uint8_t collected; } Heart;

Bird bird;
Pipe pipe[3];
Coin coins[3];
Heart hearts[3];
int score = 0;
int best_score = 0;
int health = 6; // Now in half-hearts: 6 = 3 full hearts
int hurting_timer = 0;
int fade_timer = 0;
int ignore_input_timer = 0;
uint8_t game_state = STATE_COVER;
int ground_damage_timer = 0; // Timer for ground damage
uint8_t was_on_ground = 0;
int ds0_flash_timer = 0; // DS0 LED flash timer

// Simple PRNG
uint32_t rand_seed = 12345;

// Clouds
int cloud_x[NUM_CLOUDS], cloud_y[NUM_CLOUDS];

// ==================== FUNCTION PROTOTYPES ====================
void show_cover_page(void);
void show_ending_page(void);
void game_init(void);
void reset_level(void);
void update(void);
void render(void);
void draw_brick(int x, int y, uint16_t color);
void draw_coin(int x, int y);
void draw_heart(int x, int y);
void draw_small_heart(int x, int y, uint16_t color);
void clear_item_area(int x, int y);
int get_safe_item_y(int item_x);
uint32_t simple_rand(void);
void init_clouds(void);
void draw_sky(uint16_t x, uint16_t y, uint16_t w, uint16_t h);
void draw_ground(uint16_t x, uint16_t y, uint16_t w, uint16_t h);
int get_max_pipe_x(void);
int get_max_coin_x(void);
int get_max_heart_x(void);

// ==================== RANDOM NUMBER GENERATOR ====================
uint32_t simple_rand(void)
{
    rand_seed = rand_seed * 1103515245 + 12345;
    return (rand_seed / 65536) % 32768;
}
// ==================== MAX X FUNCTIONS ====================
int get_max_pipe_x(void) {
    int mx = pipe[0].x;
    for(int i=1; i<3; i++) if(pipe[i].x > mx) mx = pipe[i].x;
    return mx;
}
int get_max_coin_x(void) {
    int mx = coins[0].x;
    for(int i=1; i<3; i++) if(coins[i].x > mx) mx = coins[i].x;
    return mx;
}
int get_max_heart_x(void) {
    int mx = hearts[0].x;
    for(int i=1; i<3; i++) if(hearts[i].x > mx) mx = hearts[i].x;
    return mx;
}
int get_safe_item_y(int item_x)
{
    int attempt = 0;
    int safe_y;
    while(attempt < 20) {
        safe_y = 60 + (simple_rand() % (H - GROUND_H - 120));
   
        // Check if this Y position is safe (not in any pipe)
        int is_safe = 1;
        for(int i = 0; i < 3; i++) {
            int px = pipe[i].x;
            int top = pipe[i].h;
            int bot = top + PIPE_GAP;
            int bottom_h = H - GROUND_H - bot;
       
            // Check if item will be near this pipe horizontally
            if(item_x + ITEM_SIZE > px && item_x < px + PIPE_W) {
                // Check if item overlaps with upper or lower pipe vertically
                if ((safe_y < top && safe_y + ITEM_SIZE > 0) || (safe_y < bot + bottom_h && safe_y + ITEM_SIZE > bot)) {
                    is_safe = 0;
                    break;
                }
            }
        }
   
        if(is_safe) return safe_y;
        attempt++;
    }
    // Fallback: place in middle of gap of overlapping pipe, or random if none
    int fallback_h = TOP_MIN + (simple_rand() % (TOP_MAX - TOP_MIN + 1));
    for(int i = 0; i < 3; i++) {
        if(item_x + ITEM_SIZE > pipe[i].x && item_x < pipe[i].x + PIPE_W) {
            fallback_h = pipe[i].h;
            break;
        }
    }
    return fallback_h + PIPE_GAP / 2 - ITEM_SIZE / 2;
}
void draw_brick(int x, int y, uint16_t color)
{
    if(x < 0 || x+16 > W || y < 0 || y+8 > H) return;
    lcd_fill(x, y, 16, 8, color);
    lcd_fill(x+1, y+1, 14, 6, c_orange);
    lcd_drawDot(x+8, y, color);
    lcd_drawDot(x+8, y+1, color);
    lcd_drawDot(x+8, y+6, color);
    lcd_drawDot(x+8, y+7, color);
    lcd_drawDot(x, y+4, color);
    lcd_drawDot(x+15, y+4, color);
}
void draw_coin(int x, int y)
{
    lcd_fill(x+2, y, ITEM_SIZE-4, ITEM_SIZE, c_gold);
    lcd_fill(x, y+2, ITEM_SIZE, ITEM_SIZE-4, c_gold);
    lcd_fill(x+4, y+3, 2, 2, c_yellow);
    lcd_drawDot(x+2, y, c_orange);
    lcd_drawDot(x+ITEM_SIZE-3, y, c_orange);
    lcd_drawDot(x+2, y+ITEM_SIZE-1, c_orange);
    lcd_drawDot(x+ITEM_SIZE-3, y+ITEM_SIZE-1, c_orange);
    lcd_drawDot(x, y+2, c_orange);
    lcd_drawDot(x, y+ITEM_SIZE-3, c_orange);
    lcd_drawDot(x+ITEM_SIZE-1, y+2, c_orange);
    lcd_drawDot(x+ITEM_SIZE-1, y+ITEM_SIZE-3, c_orange);
}
void draw_heart(int x, int y)
{
    lcd_fill(x+2, y, 4, 4, c_red);
    lcd_fill(x+6, y, 4, 4, c_red);
    lcd_fill(x+1, y+3, 10, 4, c_red);
    lcd_fill(x+2, y+7, 8, 2, c_red);
    lcd_fill(x+3, y+9, 6, 2, c_red);
    lcd_fill(x+4, y+11, 4, 1, c_red);
}
void draw_small_heart(int x, int y, uint16_t color)
{
    lcd_fill(x+1, y, 2, 2, color);
    lcd_fill(x+3, y, 2, 2, color);
    lcd_fill(x, y+1, 6, 3, color);
    lcd_fill(x+1, y+4, 4, 2, color);
    lcd_fill(x+2, y+6, 2, 1, color);
}
void clear_item_area(int x, int y)
{
    draw_sky(x, y, ITEM_SIZE, ITEM_SIZE);
}
void init_clouds(void)
{
    for(int i = 0; i < NUM_CLOUDS; i++) {
        cloud_x[i] = simple_rand() % (W - 100);
        cloud_y[i] = simple_rand() % (H - GROUND_H - 100) + 20;
    }
}
void draw_sky(uint16_t sx, uint16_t sy, uint16_t sw, uint16_t sh)
{
    lcd_fill(sx, sy, sw, sh, c_cyan);
    for(int i = 0; i < NUM_CLOUDS; i++) {
        int cx = cloud_x[i];
        int cy = cloud_y[i];
        // Main blob
        int ix = max(sx, cx);
        int iy = max(sy, cy);
        int iw = min(sx + sw, cx + 80) - ix;
        int ih = min(sy + sh, cy + 30) - iy;
        if(iw > 0 && ih > 0) lcd_fill(ix, iy, iw, ih, c_cloud);
        // Left small blob
        ix = max(sx, cx - 20);
        iy = max(sy, cy + 5);
        iw = min(sx + sw, cx + 20) - ix;
        ih = min(sy + sh, cy + 20) - iy;
        if(iw > 0 && ih > 0) lcd_fill(ix, iy, iw, ih, c_cloud);
        // Right small blob
        ix = max(sx, cx + 60);
        iy = max(sy, cy + 5);
        iw = min(sx + sw, cx + 100) - ix;
        ih = min(sy + sh, cy + 20) - iy;
        if(iw > 0 && ih > 0) lcd_fill(ix, iy, iw, ih, c_cloud);
        // Top small blob
        ix = max(sx, cx + 20);
        iy = max(sy, cy - 10);
        iw = min(sx + sw, cx + 60) - ix;
        ih = min(sy + sh, cy + 10) - iy;
        if(iw > 0 && ih > 0) lcd_fill(ix, iy, iw, ih, c_cloud);
        // Bottom small blob
        ix = max(sx, cx + 30);
        iy = max(sy, cy + 20);
        iw = min(sx + sw, cx + 50) - ix;
        ih = min(sy + sh, cy + 35) - iy;
        if(iw > 0 && ih > 0) lcd_fill(ix, iy, iw, ih, c_cloud);
    }
}
void draw_ground(uint16_t gx, uint16_t gy, uint16_t gw, uint16_t gh) {
    lcd_fill_pattern(gx, gy, gw, gh, lava_pattern, 18, 1, gx);
    int start_bx = (gx / 18) * 18;
    for(int bx = start_bx; bx < gx + gw; bx += 18) {
        draw_brick(bx, gy, c_black); // Black "cracks" on lava
        draw_brick(bx, gy + 10, c_black);
    }
}
void show_cover_page(void)
{
    init_clouds();
    draw_sky(0, 0, W, H);
    draw_ground(0, H-GROUND_H, W, GROUND_H);
    lcd_showStringLarge(32, 100, (uint8_t*)"FLAPPY BIRD", c_yellow);
    lcd_showString(80, 160, (uint8_t*)"PRESS NUM2", c_black);
    lcd_showString(88, 180, (uint8_t*)"TO START", c_black);
   lcd_showString(50, 50, (uint8_t*)"1155212271 Siu Wai Ka ", c_red);
   lcd_showString(50, 70, (uint8_t*)"1155212273 Hui Siu Hin", c_red);
    lcd_fill(30, 210, 180, 2, c_black);
    lcd_showString(80, 220, (uint8_t*)"NUM0: JUMP", c_black);
    lcd_showString(64, 240, (uint8_t*)"COLLECT COINS!", c_black);
}
void show_ending_page(void)
{
    for(int i = 0; i < H; i += 20) {
        uint16_t shade = c_blue;
        if(i > 60) shade = 0x0010;
        if(i > 120) shade = 0x0008;
        if(i > 180) shade = c_black;
        lcd_fill(0, i, W, 20, shade);
    }
    int star_x[] = {30, 80, 150, 200, 120};
    int star_y[] = {20, 35, 15, 40, 50};
    for(int i = 0; i < 5; i++) {
        lcd_fill(star_x[i], star_y[i], 2, 2, c_white);
    }
    draw_ground(0, H-35, W, 35);
    lcd_showString(82, 52, (uint8_t*)"GAME OVER!", c_black);
    lcd_showString(80, 50, (uint8_t*)"GAME OVER!", c_red);
    lcd_fill(50, 75, 140, 3, c_red);
    lcd_fill(40, 90, 160, 130, c_darkgray);
    lcd_fill(43, 93, 154, 124, c_black);
    lcd_showString(80, 105, (uint8_t*)"YOUR SCORE", c_cyan);
    lcd_showNumber(110, 130, score, c_yellow);
    lcd_fill(60, 155, 120, 2, c_gray);
    lcd_showString(80, 170, (uint8_t*)"BEST SCORE", c_green);
    lcd_showNumber(110, 195, best_score, c_orange);
    lcd_fill(40, 235, 160, 2, c_white);
    lcd_showString(68, 250, (uint8_t*)"NUM2: RESTART", c_white);
    lcd_showString(80, 270, (uint8_t*)"NUM3: MENU", c_white);
}
void reset_level(void)
{
    bird.y = bird.y_old = 160;
    bird.v = 0;
    was_on_ground = 0;
    // Pipes
    pipe[0].x = pipe[0].x_old = W + (simple_rand() % 50);
    pipe[0].h = TOP_MIN + (simple_rand() % (TOP_MAX - TOP_MIN + 1));
    pipe[0].h_old = pipe[0].h;
    pipe[0].scored = 0;
    for(int i = 1; i < 3; i++) {
        pipe[i].x = pipe[i].x_old = pipe[i-1].x + 120 + (simple_rand() % 81);
        pipe[i].h = TOP_MIN + (simple_rand() % (TOP_MAX - TOP_MIN + 1));
        pipe[i].h_old = pipe[i].h;
        pipe[i].scored = 0;
    }
    // Coins
    coins[0].x = coins[0].x_old = W + 50 + (simple_rand() % 50);
    coins[0].y = get_safe_item_y(coins[0].x);
    coins[0].collected = 0;
    for(int i = 1; i < 3; i++) {
        coins[i].x = coins[i].x_old = coins[i-1].x + 120 + (simple_rand() % 81);
        coins[i].y = get_safe_item_y(coins[i].x);
        coins[i].collected = 0;
    }
    // Hearts
    hearts[0].x = hearts[0].x_old = W + 200 + (simple_rand() % 200);
    hearts[0].y = get_safe_item_y(hearts[0].x);
    hearts[0].collected = 0;
    for(int i = 1; i < 3; i++) {
        hearts[i].x = hearts[i].x_old = hearts[i-1].x + 400 + (simple_rand() % 201);
        hearts[i].y = get_safe_item_y(hearts[i].x);
        hearts[i].collected = 0;
    }
    draw_sky(0, 0, W, H - GROUND_H); // Clear the play area
    draw_ground(0, H-GROUND_H, W, GROUND_H);
    draw_sky(0, 0, W, 20);
    lcd_showNumber(10, 2, score, c_red);
}
void game_init(void)
{
    score = 0;
    health = 6;
    was_on_ground = 0;
    reset_level();
    init_clouds();
    draw_sky(0, 0, W, H);
    draw_ground(0, H-GROUND_H, W, GROUND_H);
    draw_sky(0, 0, W, 20);
    lcd_showNumber(10, 2, score, c_red);
}
void update(void)
{

    // Handle DS0 LED flash timer
    if(ds0_flash_timer > 0) {
        ds0_flash_timer--;
        if(ds0_flash_timer == 0) {
            DS0_off();
        }
    }
    if(game_state == STATE_COVER) {
        if(start_now) {
            start_now = 0;
            game_state = STATE_PLAYING;
            game_init();
        }
        return;
    }
    if(game_state == STATE_ENDING) {
        if(ignore_input_timer > 0) {
            ignore_input_timer--;
            return;
        }
        if(start_now) {
            start_now = 0;
            game_state = STATE_PLAYING;
            game_init();
            return;
        }
        if(menu_now) {
            menu_now = 0;
            score = 0;
            game_state = STATE_COVER;
            show_cover_page();
            return;
        }
        return;
    }
    if(hurting_timer > 0) hurting_timer--;
    if(game_state == STATE_FADE) {
        fade_timer--;
        if(fade_timer <= 0){
            game_state = STATE_ENDING;
            show_ending_page();
            ignore_input_timer = 50; // 1 second ignore
            start_now = 0;
            menu_now = 0;
            jump_now = 0;
        }
        return;
    }
    if(game_state == STATE_DYING) {
        bird.y_old = bird.y;
        bird.v += 1;
        if(bird.v > 10) bird.v = 10;
        bird.y += bird.v;
        if(bird.y > H-GROUND_H-BS) {
            bird.y = H-GROUND_H-BS;
            game_state = STATE_FADE;
            fade_timer = 8;
        }
        return;
    }
    if(game_state == STATE_PLAYING) {
        if(jump_now) {
            bird.v = -9;
            jump_now = 0;
        // Flash DS0 LED once
        DS0_on();
        ds0_flash_timer = 3;  // Flash for 60ms (3 ticks)
        }
        bird.y_old = bird.y;
        bird.v += 1;
        if(bird.v > 10) bird.v = 10;
        bird.y += bird.v;
        if(bird.y < 0) bird.y = 0;
        int on_ground = (bird.y >= H - GROUND_H - BS);
        if(on_ground) {
            bird.y = H - GROUND_H - BS;
            bird.v = 0; // Stop falling
            if(!was_on_ground) {
                health -= 1;
                hurting_timer = 25;
                play_hurt_sound();
                if(health <= 0) {
                    if (score > best_score) best_score = score;
                    play_gameover_sound();
                    game_state = STATE_DYING;
                    return;
                }
            }
            ground_damage_timer++;
            if(ground_damage_timer >= 50) { // 50 ticks = 1 second
                health -= 1; // Deduct 0.5 heart (1 unit)
                ground_damage_timer = 0;
                hurting_timer = 25;
                play_hurt_sound();
                if(health <= 0) {
                    if (score > best_score) best_score = score;
                    play_gameover_sound();
                    game_state = STATE_DYING;
                    return;
                }
            }
        } else {
            ground_damage_timer = 0;
        }
        was_on_ground = on_ground;
        for(int i = 0; i < 3; i++) {
            pipe[i].h_old = pipe[i].h;
            pipe[i].x_old = pipe[i].x;
            pipe[i].x -= MOVE_SPEED;
            if(!pipe[i].scored && pipe[i].x + PIPE_W < BIRD_X) {
                pipe[i].scored = 1;
                score++;
            }
            if(pipe[i].x <= -PIPE_W) {
                pipe[i].x = get_max_pipe_x() + 120 + (simple_rand() % 81);
                pipe[i].x_old = pipe[i].x;
                pipe[i].h = TOP_MIN + (simple_rand() % (TOP_MAX - TOP_MIN + 1));
                pipe[i].h_old = pipe[i].h;
                pipe[i].scored = 0;
            }
            if(pipe[i].x < BIRD_X+BS && pipe[i].x+PIPE_W > BIRD_X) {
                if(bird.y < pipe[i].h || bird.y+BS > pipe[i].h + PIPE_GAP) {
                    health -= (health <= 1) ? health : 2; // Instant die if <=0.5 heart (1 unit), else deduct full heart
                    play_hurt_sound();
                    hurting_timer = 25;
                    if(health <= 0) {
                        if (score > best_score) best_score = score;
                        play_gameover_sound();
                        game_state = STATE_DYING;
                    } else {
                        reset_level();
                    }
                    return;
                }
            }
        }
   
        for(int i = 0; i < 3; i++) {
            coins[i].x_old = coins[i].x;
            coins[i].x -= MOVE_SPEED;
       
            if(!coins[i].collected) {
                if(coins[i].x < BIRD_X+BS && coins[i].x+ITEM_SIZE > BIRD_X &&
                   coins[i].y < bird.y+BS && coins[i].y+ITEM_SIZE > bird.y) {
                    coins[i].collected = 1;
                    score++;
                }
            }
       
            // Use safe item placement when recycling
            if(coins[i].x <= -ITEM_SIZE) {
                coins[i].x = get_max_coin_x() + 120 + (simple_rand() % 81);
                coins[i].x_old = coins[i].x;
                coins[i].y = get_safe_item_y(coins[i].x);
                coins[i].collected = 0;
            }
        }
        for(int i = 0; i < 3; i++) {
            hearts[i].x_old = hearts[i].x;
            hearts[i].x -= MOVE_SPEED;
       
            if(!hearts[i].collected) {
                if(hearts[i].x < BIRD_X+BS && hearts[i].x+ITEM_SIZE > BIRD_X &&
                   hearts[i].y < bird.y+BS && hearts[i].y+ITEM_SIZE > bird.y) {
                    hearts[i].collected = 1;
                    if(health < 6) health = min(health + 2, 6); // Add full heart
                }
            }
       
            // Use safe item placement when recycling
            if(hearts[i].x <= -ITEM_SIZE) {
                hearts[i].x = get_max_heart_x() + 400 + (simple_rand() % 201);
                hearts[i].x_old = hearts[i].x;
                hearts[i].y = get_safe_item_y(hearts[i].x);
                hearts[i].collected = 0;
            }
        }
    }
}
void render(void)
{
    if(game_state != STATE_PLAYING && game_state != STATE_DYING && game_state != STATE_FADE) return;
    static uint8_t wing = 0;
    wing = !wing;
    // Bird rendering (replaced with Piskel sprite)
    int bird_clear_x = BIRD_X - 2;
    int bird_clear_y = bird.y_old - 2;
    int bird_clear_w = 20;
    int bird_clear_h = 20;
    draw_sky(bird_clear_x, bird_clear_y, bird_clear_w, bird_clear_h);
    // Redraw overlapping pipes with the cleared area
    for(int i = 0; i < 3; i++) {
        int px = pipe[i].x;
        int overlap_x = max(px, bird_clear_x);
        int overlap_w = min(px + PIPE_W, bird_clear_x + bird_clear_w) - overlap_x;
        if (overlap_w > 0) {
            int top = pipe[i].h;
            int bot = top + PIPE_GAP;
            int bottom_h = H - GROUND_H - bot;
            // Upper pipe
            int upper_overlap_y = max(0, bird_clear_y);
            int upper_overlap_h = min(top, bird_clear_y + bird_clear_h) - upper_overlap_y;
            if (upper_overlap_h > 0) {
                lcd_fill_pattern(overlap_x, upper_overlap_y, overlap_w, upper_overlap_h, pipe_body_pattern, 52, 1, overlap_x - px);
            }
            // Upper cap
            if (top - 22 >= 0) {
                int cap_y = top - 22;
                int cap_overlap_y = max(cap_y, bird_clear_y);
                int cap_overlap_h = min(top, bird_clear_y + bird_clear_h) - cap_overlap_y;
                if (cap_overlap_h > 0) {
                    lcd_fill_pattern(overlap_x, cap_overlap_y, overlap_w, cap_overlap_h, pipe_cap_pattern, 52, 1, overlap_x - px);
                }
            }
            // Lower pipe
            int lower_overlap_y = max(bot, bird_clear_y);
            int lower_overlap_h = min(bot + bottom_h, bird_clear_y + bird_clear_h) - lower_overlap_y;
            if (lower_overlap_h > 0) {
                lcd_fill_pattern(overlap_x, lower_overlap_y, overlap_w, lower_overlap_h, pipe_body_pattern, 52, 1, overlap_x - px);
            }
            // Lower cap
            int lower_cap_overlap_y = max(bot, bird_clear_y);
            int lower_cap_overlap_h = min(bot + 22, bird_clear_y + bird_clear_h) - lower_cap_overlap_y;
            if (lower_cap_overlap_h > 0) {
                lcd_fill_pattern(overlap_x, lower_cap_overlap_y, overlap_w, lower_cap_overlap_h, pipe_cap_pattern, 52, 1, overlap_x - px);
            }
        }
    }
    // Redraw overlapping ground with the cleared area
    if (bird.y_old + 18 > H - GROUND_H) {
        int g_y = max(H - GROUND_H, bird.y_old - 2);
        int g_h = bird.y_old + 18 - g_y;
        draw_ground(BIRD_X - 2, g_y, 20, g_h);
    }
    // Redraw overlapping items with the cleared area
    for(int i = 0; i < 3; i++) {
        if (!coins[i].collected && coins[i].x < BIRD_X + 18 && coins[i].x + ITEM_SIZE > BIRD_X - 2 && coins[i].y < bird.y_old + 18 && coins[i].y + ITEM_SIZE > bird.y_old - 2) {
            draw_coin(coins[i].x, coins[i].y);
        }
        if (!hearts[i].collected && hearts[i].x < BIRD_X + 18 && hearts[i].x + ITEM_SIZE > BIRD_X - 2 && hearts[i].y < bird.y_old + 18 && hearts[i].y + ITEM_SIZE > bird.y_old - 2) {
            draw_heart(hearts[i].x, hearts[i].y);
        }
    }
    // Draw new bird
    uint16_t bird_color;
    for(int py=0; py<16; py++){
        for(int px=0; px<16; px++){
            uint32_t argb = bird_sprite[py*16 + px];
            if((argb & 0xFF000000) == 0xFF000000){ // Opaque pixel
                uint16_t r = ((argb >> 16) & 0xFF) >> 3;
                uint16_t g = ((argb >> 8) & 0xFF) >> 2;
                uint16_t b = (argb & 0xFF) >> 3;
                bird_color = (r << 11) | (g << 5) | b;
                if(hurting_timer > 0) bird_color = c_red;
                lcd_drawDot(BIRD_X + px, bird.y + py, bird_color);
            }
        }
    }
    if(game_state == STATE_FADE) {
        int strip_y = bird.y + (16 - fade_timer * 2);
        draw_sky(BIRD_X, strip_y, 16, 2);
        // Redraw overlapping pipes with the strip
        for(int i = 0; i < 3; i++) {
            int px = pipe[i].x;
            int overlap_x = max(px, BIRD_X);
            int overlap_w = min(px + PIPE_W, BIRD_X + 16) - overlap_x;
            if (overlap_w > 0) {
                int top = pipe[i].h;
                int bot = top + PIPE_GAP;
                int bottom_h = H - GROUND_H - bot;
                // Upper pipe
                if (strip_y < top && strip_y + 2 > 0) {
                    int o_y = max(0, strip_y);
                    int o_h = min(top, strip_y + 2) - o_y;
                    if (o_h > 0) {
                        lcd_fill_pattern(overlap_x, o_y, overlap_w, o_h, pipe_body_pattern, 52, 1, overlap_x - px);
                    }
                }
                // Upper cap
                if (top - 22 >= 0 && strip_y < top && strip_y + 2 > top - 22) {
                    int cap_y = top - 22;
                    int o_y = max(cap_y, strip_y);
                    int o_h = min(top, strip_y + 2) - o_y;
                    if (o_h > 0) {
                        lcd_fill_pattern(overlap_x, o_y, overlap_w, o_h, pipe_cap_pattern, 52, 1, overlap_x - px);
                    }
                }
                // Lower pipe
                if (strip_y < bot + bottom_h && strip_y + 2 > bot) {
                    int o_y = max(bot, strip_y);
                    int o_h = min(bot + bottom_h, strip_y + 2) - o_y;
                    if (o_h > 0) {
                        lcd_fill_pattern(overlap_x, o_y, overlap_w, o_h, pipe_body_pattern, 52, 1, overlap_x - px);
                    }
                }
                // Lower cap
                if (strip_y < bot + 22 && strip_y + 2 > bot) {
                    int o_y = max(bot, strip_y);
                    int o_h = min(bot + 22, strip_y + 2) - o_y;
                    if (o_h > 0) {
                        lcd_fill_pattern(overlap_x, o_y, overlap_w, o_h, pipe_cap_pattern, 52, 1, overlap_x - px);
                    }
                }
            }
        }
        // Redraw overlapping ground with the strip
        if (strip_y + 2 > H - GROUND_H) {
            int g_y = max(H - GROUND_H, strip_y);
            int g_h = strip_y + 2 - g_y;
            draw_ground(BIRD_X, g_y, 16, g_h);
        }
        // Redraw overlapping items with the strip
        for(int i = 0; i < 3; i++) {
            if (!coins[i].collected && coins[i].x < BIRD_X + 16 && coins[i].x + ITEM_SIZE > BIRD_X && coins[i].y < strip_y + 2 && coins[i].y + ITEM_SIZE > strip_y) {
                draw_coin(coins[i].x, coins[i].y);
            }
            if (!hearts[i].collected && hearts[i].x < BIRD_X + 16 && hearts[i].x + ITEM_SIZE > BIRD_X && hearts[i].y < strip_y + 2 && hearts[i].y + ITEM_SIZE > strip_y) {
                draw_heart(hearts[i].x, hearts[i].y);
            }
        }
    }
    // FIX 2: OPTIMIZED PIPE RENDERING - No More Flashing!
    for(int i = 0; i < 3; i++) {
        int x = pipe[i].x;
        int x_old = pipe[i].x_old;
        int top = pipe[i].h;
        int bot = top + PIPE_GAP;
        int bottom_h = H - GROUND_H - bot;
        int old_top = pipe[i].h_old;
        int old_bot = old_top + PIPE_GAP;
        int old_bottom_h = H - GROUND_H - old_bot;
        if(x != x_old) {
            // Erase trailing edge
            int trail_x = x + PIPE_W;
            int erase_w = MOVE_SPEED;
            if(trail_x < 0) {
                erase_w += trail_x;
                trail_x = 0;
            }
            if(trail_x + erase_w > W) erase_w = W - trail_x;
            if(erase_w > 0) {
                draw_sky(trail_x, 0, erase_w, old_top);
                draw_sky(trail_x, old_bot, erase_w, old_bottom_h);
            }
        }
        if(x >= -PIPE_W && x < W) {
            // Draw leading edge body and cap
            int lead_x = (x < 0) ? 0 : x;
            int lead_w = MOVE_SPEED;
            if(x < 0) lead_w += x;
            if(lead_x + lead_w > W) lead_w = W - lead_x;
            if(lead_w > 0) {
                lcd_fill_pattern(lead_x, 0, lead_w, top, pipe_body_pattern, 52, 1, lead_x - x);
                lcd_fill_pattern(lead_x, bot, lead_w, bottom_h, pipe_body_pattern, 52, 1, lead_x - x);
                if(top - 22 >= 0) lcd_fill_pattern(lead_x, top - 22, lead_w, 22, pipe_cap_pattern, 52, 1, lead_x - x);
                lcd_fill_pattern(lead_x, bot, lead_w, 22, pipe_cap_pattern, 52, 1, lead_x - x);
            }
        }
        if (x != x_old && x > x_old) {
            // Recycling: full erase old position
            int ox = (x_old < 0) ? 0 : x_old;
            int ow = ((x_old + PIPE_W > W) ? (W - ox) : PIPE_W);
            if (ow > 0) {
                draw_sky(ox, 0, ow, old_top);
                draw_sky(ox, old_bot, ow, old_bottom_h);
            }
            // Full draw new position if visible
            int dx = (x < 0) ? 0 : x;
            int dw = ((x + PIPE_W > W) ? (W - dx) : PIPE_W);
            if (dw > 0) {
                lcd_fill_pattern(dx, 0, dw, top, pipe_body_pattern, 52, 1, dx - x);
                lcd_fill_pattern(dx, bot, dw, bottom_h, pipe_body_pattern, 52, 1, dx - x);
                if (top - 22 >= 0) lcd_fill_pattern(dx, top - 22, dw, 22, pipe_cap_pattern, 52, 1, dx - x);
                lcd_fill_pattern(dx, bot, dw, 22, pipe_cap_pattern, 52, 1, dx - x);
            }
        }
    }
    // Coin rendering
    for(int i = 0; i < 3; i++) {
        int x = coins[i].x;
        int x_old = coins[i].x_old;
   
        if(x != x_old && x_old >= 0 && x_old < W) {
            clear_item_area(x_old, coins[i].y);
        }
   
        if(!coins[i].collected && x >= 0 && x < W) {
            draw_coin(x, coins[i].y);
        }
    }
    // Heart rendering
    for(int i = 0; i < 3; i++) {
        int x = hearts[i].x;
        int x_old = hearts[i].x_old;
   
        if(x != x_old && x_old >= 0 && x_old < W) {
            clear_item_area(x_old, hearts[i].y);
        }
   
        if(!hearts[i].collected && x >= 0 && x < W) {
            draw_heart(x, hearts[i].y);
        }
    }
    // Score display
    lcd_showNumber(10, 2, score, c_red);
    // Health display - show half-hearts
    for(int i = 0; i < 3; i++) {
        uint16_t color = c_gray;
        if (health >= (i + 1) * 2) color = c_red; // Full heart
        else if (health == (i + 1) * 2 - 1) {
            // Half heart: draw left half red, right gray
            draw_small_heart(W - 20 - i * 12, 2, c_gray);
            lcd_fill(W - 20 - i * 12, 2, 3, 7, c_red); // Approximate left half
            continue;
        }
        draw_small_heart(W - 20 - i * 12, 2, color);
    }
}

#endif