#include "mlfs.h"
#include "string.h"
#include <disk/bios/bios.h>
#include <video/vbe.h>
#include <memory.h>
#include <memdef.h>

Root_Entries* g_entries = (Root_Entries*) ROOT_ENTRIES_ADDR;
MLFS_Header* g_BootHeader = (MLFS_Header*) BOOT_HEADER_ADDR;

bool FindEntry(char* name, Entry* entry, uint8_t drive_num) {
    if(strncmp(g_BootHeader->mlfs_magic_word, "SFLM", 4) != 0) {
        return false;
    }
    for (int i = 0;i < 128;i++) {
        disk_read(drive_num, g_entries->StartBlockEntries[i], entry, 1);
        if(strcmp(entry->Info.file.name, name) == 0)
            return true;
    }
    return false;
}

char* Path2Name(char* dir) {
    int charIndex = -1;
    int i = 0;
    while (*dir) {
        if(*dir == '/')
            charIndex = i + 1;
        dir++;
        i++;
    }
    dir -= i;
    if(charIndex == -1)
        return dir;
    dir += charIndex;
    return dir;
}

int subdirnum(char* dir) {
    int num = 0;
    while(*dir) {
        if(*dir == '/')
            num++;
        dir++;
    }
    return num;
}

void MLFS_init(uint8_t drive_num) {
    uint16_t cyl;
    uint8_t spt, hpc;
    if(!get_drive_param(drive_num, &cyl, &spt, &hpc)) {
        printf("<*ERR*> couldn't get drive params!\n");
        panic();
    }
    if(!bios_disk_read(drive_num, 0, g_BootHeader, 1, spt, hpc)) {
        printf("<*ERR*> couldn't read boot header!\n");
        panic();
    }
    if(!bios_disk_read(drive_num, 1, g_entries, 1, spt, hpc)) {
        printf("<*ERR*> Couldn't read root entries!\n");
        panic();
    }
    g_BootHeader->mlfs_cylinders = cyl;
    g_BootHeader->mlfs_spt = spt;
    g_BootHeader->mlfs_heads = hpc;
}

Entry* OpenFile(char* dirStr, uint8_t drive_num) {
    char* dir = &dirStr[0];
    static Entry entry;
    const uint32_t dir_base = (uint32_t) dir;
    int itemindexes[2] = {0, 0};
    int foundFirst = 0;
    for (int i = 0;i < (124 * subdirnum(dirStr));i++) {
        if(*dir == '/') {
            if(foundFirst == 1) {
                itemindexes[1] = i - 1;
            } else {
                itemindexes[0] = i + 1;       // + 1 otherwise it would add / to the begining of the item 
                foundFirst = 1;
                dir++;
                continue;
            }
            FindEntry(substr((char*) dir_base, itemindexes[0], itemindexes[1]), &entry, drive_num);
            itemindexes[1] += 2;
            itemindexes[0] = itemindexes[1];
        } else if(*dir == '\0') {
            itemindexes[1] = i;
            if(FindEntry(substr((char*) dir_base, itemindexes[0], itemindexes[1]), &entry, drive_num)) {
                return &entry;
            }
        }
        dir++;
    }
    return (void*) 0;
}

void ReadFile(Entry* entry, void* buffer, uint8_t drive_num) {
    if((entry->inode.flags & MLFS_FLAG_READABLE) == 0) {
        return;
    }

    uint32_t size = entry->Info.file.fileSizeInSector;

    int i = 0;
    for (;size > MAX_BIOS_DISK_READ;size -= MAX_BIOS_DISK_READ) {
        if(!disk_read(drive_num, entry->Info.file.blockStart + (i*MAX_BIOS_DISK_READ)
                    , buffer + (i * MAX_BIOS_DISK_READ * g_BootHeader->mlfs_bps)
                    , MAX_BIOS_DISK_READ)) {
            printf("failed to read file from disk!\n");
            panic();
        }
        i++;
    }
    if(!disk_read(drive_num, entry->Info.file.blockStart + (i*MAX_BIOS_DISK_READ)
                , buffer + (i * MAX_BIOS_DISK_READ * g_BootHeader->mlfs_bps), size)) {
        printf("failed to read file from disk!\n");
        panic();
    }
}

void CloseFile(Entry* entry) {
    entry = (void*) 0;
}

