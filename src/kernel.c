#include "drivers/vga.h"
#include "lib/kprintf.h"

#include <stdint.h>

void kernel_main(void)
{
    vga_init();
    kprintf("Hello, Kernel!\n");

    kprintf("Number: %d\n", 123);
    kprintf("Unsigned: %u\n", 4000000000u);

    kprintf("Hex: 0x%x\n", 0xDEADBEEF);
    kprintf("Character: %c\n", 'A');

    kprintf("String: %s\n", "Hello World");

    kprintf("Pointer: %p\n", (void*)0xB8000);
}
