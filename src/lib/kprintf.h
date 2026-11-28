#ifndef KPRINTF_H
#define KPRINTF_H

#include <stdarg.h>

#define ANSI_RESET "\033[0m"

#define ANSI_BLACK   "\033[30m"
#define ANSI_RED     "\033[31m"
#define ANSI_GREEN   "\033[32m"
#define ANSI_YELLOW  "\033[33m"
#define ANSI_BLUE    "\033[34m"
#define ANSI_MAGENTA "\033[35m"
#define ANSI_CYAN    "\033[36m"
#define ANSI_WHITE   "\033[37m"

#define ANSI_BRIGHT_BLACK   "\033[90m"
#define ANSI_BRIGHT_RED     "\033[91m"
#define ANSI_BRIGHT_GREEN   "\033[92m"
#define ANSI_BRIGHT_YELLOW  "\033[93m"
#define ANSI_BRIGHT_BLUE    "\033[94m"
#define ANSI_BRIGHT_MAGENTA "\033[95m"
#define ANSI_BRIGHT_CYAN    "\033[96m"
#define ANSI_BRIGHT_WHITE   "\033[97m"

#define KERN_RESET ANSI_RESET

#define KERN_EMERG   ANSI_BRIGHT_RED
#define KERN_ALERT   ANSI_BRIGHT_RED
#define KERN_CRIT    ANSI_BRIGHT_RED
#define KERN_ERR     ANSI_RED
#define KERN_WARNING ANSI_YELLOW
#define KERN_NOTICE  ANSI_BRIGHT_CYAN
#define KERN_INFO    ANSI_GREEN
#define KERN_DEBUG   ANSI_BRIGHT_BLACK

#define KLOG(level, tag, fmt, ...)                                             \
    kprintf(level "[" tag "] " fmt ANSI_RESET "\n", ##__VA_ARGS__)

#define KEMERG(fmt, ...)  KLOG(KERN_EMERG, "EMERG", fmt, ##__VA_ARGS__)
#define KALERT(fmt, ...)  KLOG(KERN_ALERT, "ALERT", fmt, ##__VA_ARGS__)
#define KCRIT(fmt, ...)   KLOG(KERN_CRIT, "CRIT", fmt, ##__VA_ARGS__)
#define KERR(fmt, ...)    KLOG(KERN_ERR, "ERR", fmt, ##__VA_ARGS__)
#define KWARN(fmt, ...)   KLOG(KERN_WARNING, "WARN", fmt, ##__VA_ARGS__)
#define KNOTICE(fmt, ...) KLOG(KERN_NOTICE, "NOTICE", fmt, ##__VA_ARGS__)
#define KINFO(fmt, ...)   KLOG(KERN_INFO, "INFO", fmt, ##__VA_ARGS__)
#define KDEBUG(fmt, ...)  KLOG(KERN_DEBUG, "DEBUG", fmt, ##__VA_ARGS__)

void kprintf(const char* format, ...);
void kvprintf(const char* format, va_list args);

#endif
