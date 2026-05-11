#pragma once

#include <stdint.h>
#include "../../../bootloader/stage2/fs/mlfs.h"

#define MAX_BIOS_DISK_READ 128

int get_drive_param(uint8_t drive_num, uint16_t* cyl, uint8_t* spt, uint8_t* hpc);
int bios_disk_read(uint8_t drive_num, uint16_t lba, void* bf, uint16_t sectors, uint8_t spt, uint8_t hpc);

int disk_read(uint8_t drive_num, uint16_t lba, void* bf, uint16_t sectors);
