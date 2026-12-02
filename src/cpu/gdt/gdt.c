#include "gdt.h"

#include "lib/string.h"

#include <stddef.h>
#include <stdint.h>

typedef struct __attribute__((packed))
{
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t  base_middle;
    uint8_t  access;
    uint8_t  granularity;
    uint8_t  base_high;
} gdt_entry_t;

typedef struct __attribute__((packed))
{
    uint16_t limit;
    uint32_t base;
} gdt_ptr_t;

typedef struct __attribute__((packed))
{
    uint32_t prev_tss;

    uint32_t esp0;
    uint16_t ss0;
    uint16_t padding1;

    uint32_t esp1;
    uint16_t ss1;
    uint16_t padding2;

    uint32_t esp2;
    uint16_t ss2;
    uint16_t padding3;

    uint32_t cr3;
    uint32_t eip;
    uint32_t eflags;

    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t ebx;

    uint32_t esp;
    uint32_t ebp;
    uint32_t esi;
    uint32_t edi;

    uint16_t es;
    uint16_t padding4;

    uint16_t cs;
    uint16_t padding5;

    uint16_t ss;
    uint16_t padding6;

    uint16_t ds;
    uint16_t padding7;

    uint16_t fs;
    uint16_t padding8;

    uint16_t gs;
    uint16_t padding9;

    uint16_t ldt;
    uint16_t padding10;

    uint16_t trap;
    uint16_t iomap_base;
} tss_entry_t;

typedef char tss_size_check[sizeof(tss_entry_t) == 104 ? 1 : -1];

static gdt_entry_t gdt[6];
static gdt_ptr_t   gdtr;
static tss_entry_t tss;

extern void gdt_flush(uint32_t gdtr_address);
extern void tss_flush(uint32_t selector);

extern uint8_t stack_top[];

static void gdt_set_gate(uint8_t  index,
                         uint32_t base,
                         uint32_t limit,
                         uint8_t  access,
                         uint8_t  granularity)
{
    gdt[index].base_low    = base & 0xFFFF;
    gdt[index].base_middle = (base >> 16) & 0xFF;
    gdt[index].base_high   = (base >> 24) & 0xFF;

    gdt[index].limit_low = limit & 0xFFFF;

    gdt[index].granularity = ((limit >> 16) & 0x0F) | (granularity & 0xF0);

    gdt[index].access = access;
}

void gdt_init(void)
{
    memset(gdt, 0, sizeof(gdt));
    memset(&tss, 0, sizeof(tss));

    gdtr.limit = sizeof(gdt) - 1;
    gdtr.base  = (uint32_t)&gdt;

    gdt_set_gate(0, 0, 0, 0, 0);

    gdt_set_gate(1, 0, 0xFFFFF, 0x9A, 0xC0);

    gdt_set_gate(2, 0, 0xFFFFF, 0x92, 0xC0);

    gdt_set_gate(3, 0, 0xFFFFF, 0xFA, 0xC0);

    gdt_set_gate(4, 0, 0xFFFFF, 0xF2, 0xC0);

    tss.ss0        = GDT_KERNEL_DATA;
    tss.esp0       = (uint32_t)stack_top;
    tss.iomap_base = sizeof(tss);

    gdt_set_gate(5, (uint32_t)&tss, sizeof(tss) - 1, 0x89, 0x00);

    gdt_flush((uint32_t)&gdtr);

    tss_flush(GDT_TSS);
}
