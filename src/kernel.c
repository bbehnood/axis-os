#include "drivers/vga.h"
#include "lib/kprintf.h"

void kernel_main(void)
{
    vga_init();

    kprintf(ANSI_GREEN "[INFO] " ANSI_RESET "Kernel initialized!\n");

    kprintf(ANSI_BRIGHT_RED "[PANIC] " ANSI_RESET
                            "Something went terribly wrong!\n");

    kprintf(ANSI_YELLOW "[WARN] " ANSI_RESET "Low memory!\n");
}
