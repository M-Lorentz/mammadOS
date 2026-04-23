#pragma once
#include <stdint.h>

typedef struct {
    uint8_t drive;
    char name[40];
} device;

// typedef struct {
//     uint8_t general_config[20];
//     uint8_t serial_num[20];
//     uint32_t res1;
//     uint64_t revision;
//     char name[40];
//     uint32_t sectors;
//     uint64_t lba48_sectors;
//     uint16_t lba48_flags;           // bit 10: LBA 48 supported
//     uint16_t security_stat;
//     uint16_t NV_cache_size;
//     uint8_t res2[256];
// } __attribute__((packed)) Disk;
