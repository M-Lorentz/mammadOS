export BUILD_DIR=$(abspath build)
export SRC_DIR=$(abspath src)
SRC_DIR=src
FORMAT=$(HOME)/mlfs2/build/format
COPY=$(HOME)/mlfs2/build/copy
ASM=nasm

.PHONY: run

disk: $(BUILD_DIR)/disk.img

$(BUILD_DIR)/disk.img: bootloader kernel
	@dd if=/dev/zero of=$(BUILD_DIR)/disk.img bs=1 count=1
	@$(FORMAT) $(BUILD_DIR)/disk.img $(BUILD_DIR)/stage1.bin 20480
	@$(COPY) $(BUILD_DIR)/disk.img $(BUILD_DIR)/stage2.bin
	@$(COPY) $(BUILD_DIR)/disk.img $(BUILD_DIR)/kernel.elf
	@$(COPY) $(BUILD_DIR)/disk.img ./fonts/font12.psfu
	@$(COPY) $(BUILD_DIR)/disk.img ./fonts/font8.psfu
	@$(COPY) $(BUILD_DIR)/disk.img ./fonts/font16.psfu
	@$(COPY) $(BUILD_DIR)/disk.img ./fonts/cp850-8x16.psf
	@$(COPY) $(BUILD_DIR)/disk.img ./test.txt

# # # # # # # # # #
#                 #
#    bootloader   #
#                 #
# # # # # # # # # #

bootloader: stage1 stage2

stage1: $(BUILD_DIR)/stage1.bin

$(BUILD_DIR)/stage1.bin: $(SRC_DIR)/bootloader/stage1/stage1.asm
	@mkdir -p build
	@$(ASM) -g $(SRC_DIR)/bootloader/stage1/stage1.asm -f bin -o $(BUILD_DIR)/stage1.bin

stage2: $(BUILD_DIR)/stage2.bin

$(BUILD_DIR)/stage2.bin: $(SRC_DIR)/bootloader/stage2
	@$(MAKE) -C $(SRC_DIR)/common
	@$(MAKE) -C $(SRC_DIR)/bootloader/stage2


# # # # # # # # # #
#                 #
#      kernel     #
#                 #
# # # # # # # # # #

kernel: $(BUILD_DIR)/kernel.elf

$(BUILD_DIR)/kernel.elf: $(SRC_DIR)/kernel/entry.asm
	@$(MAKE) -C $(SRC_DIR)/kernel


# # # # # # # # # #
#                 #
#       run       #
#                 #
# # # # # # # # # #

run:
	qemu-system-x86_64 -hda $(BUILD_DIR)/disk.img


# # # # # # # # # #
#                 #
#      clean      #
#                 #
# # # # # # # # # #

clean:
	rm -r $(BUILD_DIR)
