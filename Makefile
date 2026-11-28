NAME := axis-os

CC   := i686-elf-gcc
AS   := nasm
QEMU := qemu-system-i386

SRC_DIR   := src
BUILD_DIR := build
ISO_DIR   := $(BUILD_DIR)/iso
ISO       := $(BUILD_DIR)/$(NAME).iso
KERNEL    := $(BUILD_DIR)/kernel.elf
GRUB_CFG  := iso/boot/grub/grub.cfg

C_SRCS   := $(shell find $(SRC_DIR) -name '*.c')
ASM_SRCS := $(shell find $(SRC_DIR) -name '*.asm')

C_OBJS   := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.c.o,$(C_SRCS))
ASM_OBJS := $(patsubst $(SRC_DIR)/%.asm,$(BUILD_DIR)/%.asm.o,$(ASM_SRCS))
OBJS     := $(ASM_OBJS) $(C_OBJS)
DEPS     := $(C_OBJS:.o=.d)

CFLAGS   := -std=gnu99 -ffreestanding -O2 -g \
           -Wall -Wextra -fno-stack-protector \
           -MMD -MP
ASFLAGS  := -f elf32 -g -F dwarf
LDFLAGS  := -T linker.ld -ffreestanding -nostdlib -Wl,--build-id=none
LIBFLAGS := -lgcc

CFLAGS  += -I$(SRC_DIR)
ASFLAGS += -I$(SRC_DIR)/

.PHONY: all clean iso run run-kernel debug check
.DELETE_ON_ERROR:

all: $(KERNEL)

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/%.c.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.asm.o: $(SRC_DIR)/%.asm
	@mkdir -p $(@D)
	$(AS) $(ASFLAGS) $< -o $@

$(KERNEL): $(OBJS) linker.ld
	$(CC) $(LDFLAGS) -o $@ $(OBJS) $(LIBFLAGS)
	grub-file --is-x86-multiboot $@

check: $(KERNEL)
	@echo "Multiboot header verified!"

$(ISO): $(KERNEL) $(GRUB_CFG)
	rm -rf $(ISO_DIR)
	mkdir -p $(ISO_DIR)/boot/grub
	cp $(KERNEL) $(ISO_DIR)/boot/kernel.elf
	cp $(GRUB_CFG) $(ISO_DIR)/boot/grub/grub.cfg
	grub-mkrescue -o $@ $(ISO_DIR)

iso: $(ISO)

run: $(ISO)
	$(QEMU) -cdrom $<

run-kernel: $(KERNEL)
	$(QEMU) -kernel $<

debug: $(ISO)
	$(QEMU) -cdrom $< -s -S

clean:
	rm -rf $(BUILD_DIR)

-include $(DEPS)
