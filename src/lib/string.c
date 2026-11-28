#include "string.h"

#include <stddef.h>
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

int strcmp(const char* a, const char* b)
{
    while (*a && (*a == *b))
    {
        a++;
        b++;
    }

    return (unsigned char)*a - (unsigned char)*b;
}

int strncmp(const char* s1, const char* s2, size_t n)
{
    while (n > 0)
    {
        unsigned char c1 = (unsigned char)*s1;
        unsigned char c2 = (unsigned char)*s2;

        if (c1 != c2)
            return c1 - c2;

        if (c1 == '\0')
            return 0;

        s1++;
        s2++;
        n--;
    }

    return 0;
}

char* strcpy(char* dest, const char* src)
{
    char* original = dest;

    while ((*dest++ = *src++) != '\0')
        ;

    return original;
}

char* strncpy(char* dest, const char* src, size_t n)
{
    char* original = dest;

    size_t i = 0;

    while (i < n && src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }

    while (i < n)
    {
        dest[i] = '\0';
        i++;
    }

    return original;
}

size_t strlen(const char* str)
{
    size_t len = 0;

    while (str[len] != '\0')
        len++;

    return len;
}
