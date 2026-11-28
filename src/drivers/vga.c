#include "vga.h"

#include <stdbool.h>
#include <stdint.h>

typedef enum
{
    ANSI_NORMAL,
    ANSI_ESCAPE,
    ANSI_CSI
} ansi_state_t;

static uint16_t* const VGA_MEMORY = (uint16_t*)0xB8000;

static uint8_t cursor_x;
static uint8_t cursor_y;

static uint8_t current_color;

static ansi_state_t ansi_state = ANSI_NORMAL;

static uint8_t foreground;
static uint8_t background;

static uint8_t parameters[8];
static uint8_t parameter_count;
static uint8_t current_parameter;
static bool    parameter_present;

static const uint8_t ansi_to_vga[] = {
    0,  // Black
    4,  // Red
    2,  // Green
    6,  // Yellow (Brown)
    1,  // Blue
    5,  // Magenta
    3,  // Cyan
    7,  // White
};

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

static void vga_write_char(char c)
{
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

static void ansi_apply_sgr(void)
{
    for (uint8_t i = 0; i < parameter_count; i++)
    {
        uint8_t code = parameters[i];

        if (code == 0)
        {
            foreground = 7;
            background = 0;
        }
        else if (code >= 30 && code <= 37)
        {
            foreground = ansi_to_vga[code - 30];
        }
        else if (code >= 40 && code <= 47)
        {
            background = ansi_to_vga[code - 40];
        }
        else if (code >= 90 && code <= 97)
        {
            foreground = ansi_to_vga[code - 90] + 8;
        }
        else if (code >= 100 && code <= 107)
        {
            background = ansi_to_vga[code - 100] + 8;
        }
    }

    vga_set_color(foreground, background);
}

static void ansi_reset_parser(void)
{
    ansi_state        = ANSI_NORMAL;
    parameter_count   = 0;
    current_parameter = 0;
    parameter_present = false;
}

static void ansi_push_parameter(void)
{
    if (parameter_count < sizeof(parameters))
    {
        parameters[parameter_count++] =
            parameter_present ? current_parameter : 0;
    }

    current_parameter = 0;
    parameter_present = false;
}

void vga_init(void)
{
    cursor_x = 0;
    cursor_y = 0;

    foreground = 7;
    background = 0;

    ansi_reset_parser();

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
    switch (ansi_state)
    {
    case ANSI_NORMAL:
        if (c == '\033')
        {
            ansi_state = ANSI_ESCAPE;
            return;
        }

        switch (c)
        {
        case '\n':
            cursor_x = 0;
            cursor_y++;

            if (cursor_y >= VGA_HEIGHT)
                vga_scroll();

            return;

        case '\r':
            cursor_x = 0;
            return;

        case '\b':
            if (cursor_x > 0)
                cursor_x--;

            return;

        case '\t':
            cursor_x = (cursor_x + 4) & ~3;

            if (cursor_x >= VGA_WIDTH)
            {
                cursor_x = 0;
                cursor_y++;

                if (cursor_y >= VGA_HEIGHT)
                    vga_scroll();
            }

            return;

        default:
            vga_write_char(c);
            return;
        }

    case ANSI_ESCAPE:
        if (c == '[')
        {
            ansi_state = ANSI_CSI;

            parameter_count   = 0;
            current_parameter = 0;
            parameter_present = false;
        }
        else
        {
            ansi_reset_parser();
        }

        return;

    case ANSI_CSI:
        if (c >= '0' && c <= '9')
        {
            uint16_t value = current_parameter * 10 + (c - '0');

            if (value > 255)
            {
                ansi_reset_parser();
                return;
            }

            current_parameter = value;
            parameter_present = true;
        }
        else if (c == ';')
        {
            if (parameter_count >= sizeof(parameters))
            {
                ansi_reset_parser();
                return;
            }

            ansi_push_parameter();
        }
        else if (c == 'm')
        {
            if (parameter_count >= sizeof(parameters))
            {
                ansi_reset_parser();
                return;
            }

            ansi_push_parameter();

            ansi_apply_sgr();
            ansi_reset_parser();
        }
        else
        {
            ansi_reset_parser();
        }

        return;
    }
}

void vga_puts(const char* s)
{
    while (*s)
    {
        vga_putc(*s++);
    }
}
