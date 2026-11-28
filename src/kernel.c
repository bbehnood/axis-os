#include <stdint.h>

void kernel_main(void)
{
    volatile uint16_t* const VGA_MEMORY = (volatile uint16_t*)0xB8000;

    char* msg = "Hello, World!";
    for (int i = 0; msg[i] != '\0'; i++)
        VGA_MEMORY[i] = (uint16_t)msg[i] | (uint16_t)(0x0F << 8);
}
