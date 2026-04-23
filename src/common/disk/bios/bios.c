#include "bios.h"
#include <io.h>

extern MLFS_Header* g_BootHeader;

int disk_read(uint8_t drive_num, uint16_t lba, void* bf, uint16_t sectors) {
    NMI_disable();
    int ret = bios_disk_read(drive_num, lba, bf, sectors, g_BootHeader->mlfs_spt, g_BootHeader->mlfs_heads);
    NMI_enable();
    return ret;
}
