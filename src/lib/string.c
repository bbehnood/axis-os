#include "string.h"

#include <stdint.h>

void* memset(void* dest, int value, size_t count)
{
    unsigned char* ptr = (unsigned char*)dest;

    while (count--)
        *ptr++ = (unsigned char)value;

    return dest;
}

void* memcpy(void* dest, const void* src, size_t count)
{
    unsigned char*       d = (unsigned char*)dest;
    const unsigned char* s = (const unsigned char*)src;

    for (size_t i = 0; i < count; i++)
        d[i] = s[i];

    return dest;
}

void* memmove(void* dest, const void* src, size_t count)
{
    unsigned char*       d = dest;
    const unsigned char* s = src;

    if (count == 0 || d == s)
        return dest;

    if ((uintptr_t)d < (uintptr_t)s)
    {
        for (size_t i = 0; i < count; i++)
            d[i] = s[i];
    }
    else
    {
        for (size_t i = count; i > 0; i--)
            d[i - 1] = s[i - 1];
    }

    return dest;
}

int memcmp(const void* ptr1, const void* ptr2, size_t count)
{
    const unsigned char* a = (const unsigned char*)ptr1;
    const unsigned char* b = (const unsigned char*)ptr2;

    for (size_t i = 0; i < count; i++)
    {
        if (a[i] != b[i])
            return (int)a[i] - (int)b[i];
    }

    return 0;
}
