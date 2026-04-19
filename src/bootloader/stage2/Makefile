# SRC_DIR?=src
ASM?=nasm
CC=i686-elf-gcc
CFILES=$(wildcard *.c) $(wildcard */*.c)
ASMFILES=$(wildcard *.asm) $(wildcard */*.asm)
COBJFILES=$(patsubst %.c, $(BUILD_DIR)/stage2/c/%.obj, $(CFILES))
ASMOBJFILES=$(patsubst %.asm, $(BUILD_DIR)/stage2/asm/%.obj, $(ASMFILES))
COMMONCOBJFILES=$(wildcard $(BUILD_DIR)/common/x86/c/*.obj) $(wildcard $(BUILD_DIR)/common/x86/c/*/*.obj) $(wildcard $(BUILD_DIR)/common/x86/c/*/*/*.obj)
COMMONASMOBJFILES=$(wildcard $(BUILD_DIR)/common/x86/asm/*.obj) $(wildcard $(BUILD_DIR)/common/x86/asm/*/*.obj) $(wildcard $(BUILD_DIR)/common/x86/asm/*/*/*.obj)
CFLAGS=-std=c99 -g -ffreestanding -nostdlib -Wall -Wno-error -Wno-unused-variable \
		-I. -I../../common
LDFLAGS=-T linker.ld -nostdlib

.PHONY: all stage2 clean always

all: stage2

stage2: $(BUILD_DIR)/stage2.bin

$(BUILD_DIR)/stage2.bin: $(ASMOBJFILES) $(COBJFILES) $(COMMONASMOBJFILES) $(COMMONCOBJFILES)
	$(CC) $(LDFLAGS) -Wl,--oformat=binary -Wl,-Map=$(BUILD_DIR)/stage2.map -o $@ $^ -lgcc

$(BUILD_DIR)/stage2/c/%.obj: %.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR)/stage2/asm/%.obj: %.asm
	mkdir -p $(@D)
	$(ASM) -f elf -o $@ $<
