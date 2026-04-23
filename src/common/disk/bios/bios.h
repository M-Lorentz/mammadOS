#pragma once

#include <stdint.h>
#include <fs/mlfs.h>

// int get_disk_info(uint8_t drive_num, Disk* disk);;
int get_drive_param(uint8_t drive_num, uint16_t* cyl, uint8_t* spt, uint8_t* hpc);
int bios_disk_read(uint8_t drive_num, uint16_t lba, void* bf, uint16_t sectors, uint8_t spt, uint8_t hpc);

int disk_read(uint8_t drive_num, uint16_t lba, void* bf, uint16_t sectors);
