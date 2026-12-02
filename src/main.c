#include "cpu/gdt/gdt.h"
#include "drivers/vga.h"
#include "lib/kprintf.h"
#include "panic.h"

#include <stddef.h>

void kernel_main(void)
{
    vga_init();
    gdt_init();

    KINFO("Axis OS initialized!");
    KINFO("GDT loaded successfully.");
    KINFO("TSS loaded successfully.");

    KINFO("Kernel initialized!");

    KDEBUG("VGA memory: %p", (void*)0xB8000);

    KWARN("Memory is running low: %u MB", 16);

    KERR("Failed to initialize paging!");

    KCRIT("Kernel integrity check failed!");

    KEMERG("System is going down!");

    ASSERT(NULL);
}
