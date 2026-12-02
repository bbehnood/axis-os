#include "panic.h"

#include "lib/kprintf.h"

_Noreturn void panic_impl(const char* message,
                          const char* file,
                          const char* function,
                          int         line)
{
    __asm__ volatile("cli" ::: "memory");

    kprintf("\n");

    kprintf(ANSI_BRIGHT_WHITE ANSI_RED
            "========================================\n");
    kprintf(ANSI_BRIGHT_WHITE ANSI_RED
            "              KERNEL PANIC              \n");
    kprintf(ANSI_BRIGHT_WHITE ANSI_RED
            "========================================\n");

    kprintf(ANSI_RESET);

    kprintf(KERN_CRIT "[PANIC] %s\n", message ? message : "(no message)");

    kprintf(KERN_WARNING "[LOCATION] %s:%d\n", file, line);

    kprintf(KERN_WARNING "[FUNCTION] %s\n", function);

    kprintf(KERN_CRIT "[SYSTEM] Kernel execution halted.\n");

    kprintf(ANSI_BRIGHT_WHITE ANSI_RED
            "========================================\n" ANSI_RESET);

    for (;;)
        __asm__ volatile("hlt");
}
