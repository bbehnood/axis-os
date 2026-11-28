#include "drivers/vga.h"

#include <stdint.h>

void kernel_main(void)
{
    vga_init();
    vga_puts("Hello, World!\n");
    vga_puts("Hello, World!\n");
}
