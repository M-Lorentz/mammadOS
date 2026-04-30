# BUILD_DIR?=build
SRC_DIR?=src
ASM?=nasm
CC_i686=i686-elf-gcc
CC_x86_64=x86_64-elf-gcc
CFILES=$(wildcard *.c) $(wildcard */*.c) $(wildcard */*/*.c) $(wildcard */*/*/*.c) $(wildcard */*/*/*/*.c)
ASMFILES=$(wildcard *.asm) $(wildcard */*.asm) $(wildcard */*/*.asm) $(wildcard */*/*/*.asm)$(wildcard */*/*/*/*.asm)
COBJFILES_x86=$(patsubst %.c, $(BUILD_DIR)/common/x86/c/%.obj, $(CFILES))
ASMOBJFILES_x86=$(patsubst %.asm, $(BUILD_DIR)/common/x86/asm/%.obj, $(ASMFILES))
COBJFILES_x86_64=$(patsubst %.c, $(BUILD_DIR)/common/x86_64/c/%.obj, $(CFILES))
ASMOBJFILES_x86_64=$(patsubst %.asm, $(BUILD_DIR)/common/x86_64/asm/%.obj, $(ASMFILES))
CFLAGS_i686=-std=c99 -g -ffreestanding -nostdlib -Wall -I. -I./video/
CFLAGS_x86_64=-std=c99 -g -mno-red-zone -mcmodel=kernel -fno-pic -fno-pie -ffreestanding -nostdlib -Wall -I. -I./video/

.PHONY: all common clean always

all: common

common: $(COBJFILES_x86) $(ASMOBJFILES_x86) $(COBJFILES_x86_64) $(ASMOBJFILES_x86_64)

# i686-elf
$(BUILD_DIR)/common/x86/c/%.obj: %.c
	@mkdir -p $(@D)
	$(CC_i686) $(CFLAGS_i686) -c -o $@ $<

$(BUILD_DIR)/common/x86/asm/%.obj: %.asm
	@mkdir -p $(@D)
	$(ASM) -f elf -o $@ $<

# x86_64-elf
$(BUILD_DIR)/common/x86_64/c/%.obj: %.c
	@mkdir -p $(@D)
	$(CC_x86_64) $(CFLAGS_x86_64) -c -o $@ $<

$(BUILD_DIR)/common/x86_64/asm/%.obj: %.asm
	@mkdir -p $(@D)
	$(ASM) -f elf64 -F dwarf -o $@ $<
