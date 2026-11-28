#include "vga.h"

#include <stdint.h>

static uint16_t* const VGA_MEMORY = (uint16_t*)0xB8000;

static uint8_t cursor_x;
static uint8_t cursor_y;

static uint8_t current_color;

static inline uint16_t vga_entry(char c, vga_color_t color)
{
    return (uint16_t)c | ((uint16_t)color << 8);
}

static inline void vga_scroll(void)
{
    for (int y = 1; y < VGA_HEIGHT; y++)
    {
        for (int x = 0; x < VGA_WIDTH; x++)
        {
            VGA_MEMORY[(y - 1) * VGA_WIDTH + x] = VGA_MEMORY[y * VGA_WIDTH + x];
        }
    }

    for (int x = 0; x < VGA_WIDTH; x++)
    {
        VGA_MEMORY[(VGA_HEIGHT - 1) * VGA_WIDTH + x] =
            vga_entry(' ', current_color);
    };

    cursor_y = VGA_HEIGHT - 1;
};

void vga_init(void)
{
    cursor_x = 0;
    cursor_y = 0;

    vga_set_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
    vga_clear();
}

void vga_clear(void)
{
    for (int y = 0; y < VGA_HEIGHT; y++)
        for (int x = 0; x < VGA_WIDTH; x++)
            VGA_MEMORY[y * VGA_WIDTH + x] = vga_entry(' ', current_color);
}

void vga_set_color(vga_color_t fg, vga_color_t bg)
{
    current_color = (bg << 4) | fg;
}

void vga_set_cursor(uint8_t x, uint8_t y)
{
    cursor_x = x;
    cursor_y = y;
}

void vga_putc(char c)
{
    if (c == '\n')
    {
        cursor_x = 0;
        cursor_y++;

        if (cursor_y >= VGA_HEIGHT)
            vga_scroll();

        return;
    }

    VGA_MEMORY[cursor_y * VGA_WIDTH + cursor_x] = vga_entry(c, current_color);

    cursor_x++;

    if (cursor_x >= VGA_WIDTH)
    {
        cursor_x = 0;
        cursor_y++;

        if (cursor_y >= VGA_HEIGHT)
            vga_scroll();
    }
}

void vga_puts(const char* s)
{
    while (*s)
    {
        vga_putc(*s++);
    }
}
