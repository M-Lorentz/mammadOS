ASM?=nasm
CC=x86_64-elf-gcc
CFILES=$(wildcard *.c) $(wildcard */*.c) $(wildcard */*/*.c) $(wildcard */*/*/*.c)
ASMFILES=$(wildcard *.asm) $(wildcard */*.asm) $(wildcard */*/*.asm) $(wildcard */*/*/*.asm)
COBJFILES=$(patsubst %.c, $(BUILD_DIR)/kernel/c/%.obj, $(CFILES))
ASMOBJFILES=$(patsubst %.asm, $(BUILD_DIR)/kernel/asm/%.obj, $(ASMFILES))
COMMONCOBJFILES=$(shell find $(BUILD_DIR)/common/x86_64/c/*.obj -not -name "memdetect.obj" -not -name "io.obj")
COMMONASMOBJFILES=$(shell find $(BUILD_DIR)/common/x86_64/asm/*.obj -not -name "io.obj")
COMMONCOBJFILES+=$(shell find $(BUILD_DIR)/common/x86_64/c/video/*.obj)
COMMONASMOBJFILES+=$(shell find $(BUILD_DIR)/common/x86_64/asm/video/*.obj)
CFLAGS=-std=c99 -g -m64 -ffreestanding -nostdlib -Wall -Wextra -Wno-unused-variable \
	   -mno-red-zone -mcmodel=kernel -fno-pic -fno-pie -Wno-error=unused-parameter -I. -I../common 
LDFLAGS=-T linker.ld -nostdlib

.PHONY: all kernel clean always

all: kernel

kernel: $(BUILD_DIR)/kernel.elf

$(BUILD_DIR)/kernel.elf: $(ASMOBJFILES) $(COBJFILES) $(COMMONCOBJFILES) $(COMMONASMOBJFILES)
	$(CC) $(LDFLAGS) -Wl,-Map=$(BUILD_DIR)/kernel.map -o $@ $^ -lgcc

$(BUILD_DIR)/kernel/c/%.obj: %.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR)/kernel/asm/%.obj: %.asm
	mkdir -p $(@D)
	$(ASM) -f elf64 -F dwarf -o $@ $<
