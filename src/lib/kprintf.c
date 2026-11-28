#include "kprintf.h"

#include "drivers/vga.h"

#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>

static void print_unsigned(uint64_t value, uint32_t base, bool uppercase)
{
    char        buffer[65];
    const char* digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";

    int i = 0;

    if (value == 0)
    {
        vga_putc('0');
        return;
    }

    while (value > 0)
    {
        buffer[i++] = digits[value % base];
        value /= base;
    }

    while (i > 0)
        vga_putc(buffer[--i]);
}

static void print_signed(int64_t value)
{
    if (value < 0)
    {
        vga_putc('-');

        print_unsigned((uint64_t)(-(value + 1)) + 1, 10, false);
    }
    else
    {
        print_unsigned((uint64_t)value, 10, false);
    }
}

void kvprintf(const char* format, va_list args)
{
    while (*format)
    {
        if (*format != '%')
        {
            vga_putc(*format++);
            continue;
        }

        format++;

        switch (*format)
        {
        case 'c':
        {
            char c = (char)va_arg(args, int);
            vga_putc(c);
            break;
        }

        case 's':
        {
            const char* s = va_arg(args, const char*);
            vga_puts(s ? s : "(null)");
            break;
        }

        case 'd':
        case 'i':
        {
            int value = va_arg(args, int);
            print_signed(value);
            break;
        }

        case 'u':
        {
            unsigned int value = va_arg(args, unsigned int);
            print_unsigned(value, 10, false);
            break;
        }

        case 'x':
        {
            unsigned int value = va_arg(args, unsigned int);
            print_unsigned(value, 16, false);
            break;
        }

        case 'X':
        {
            unsigned int value = va_arg(args, unsigned int);
            print_unsigned(value, 16, true);
            break;
        }

        case 'p':
        {
            void* ptr = va_arg(args, void*);
            vga_puts("0x");
            print_unsigned((uintptr_t)ptr, 16, false);
            break;
        }

        case '%':
        {
            vga_putc('%');
            break;
        }

        case '\0':
            return;

        default:
            vga_putc('%');
            vga_putc(*format);
            break;
        }

        format++;
    }
}

void kprintf(const char* format, ...)
{
    va_list args;

    va_start(args, format);
    kvprintf(format, args);
    va_end(args);
}
