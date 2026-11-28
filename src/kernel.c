#include "drivers/vga.h"
#include "lib/kprintf.h"
#include "lib/string.h"

void kernel_main(void)
{
    vga_init();

    char buffer[16];
    memset(buffer, 'A', 5);
    buffer[5] = '\0';

    kprintf("memset: %s\n", buffer);

    char source[] = "Kernel";
    char destination[16];

    memcpy(destination, source, sizeof(source));

    kprintf("memcpy: %s\n", destination);

    char text[] = "ABCDE";

    memmove(text + 1, text, 4);

    kprintf("memmove: %s\n", text);

    unsigned char a[] = {1, 2, 3};
    unsigned char b[] = {1, 2, 4};

    kprintf("memcmp: %d\n", memcmp(a, b, 3));
}
