#ifndef PANIC_H
#define PANIC_H

#define PANIC(msg) panic_impl(msg, __FILE__, __func__, __LINE__)

#define ASSERT(condition)                                                      \
    do                                                                         \
    {                                                                          \
        if (!(condition))                                                      \
            PANIC("Assertion failed: " #condition);                            \
    } while (0)

_Noreturn void panic_impl(const char* message,
                          const char* file,
                          const char* function,
                          int         line);

#endif
