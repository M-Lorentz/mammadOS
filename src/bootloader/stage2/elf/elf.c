#include "elf.h"
#include <stdio.h>
#include <memory.h>

void LoadKernelELF(char* path, device* dev, uint32_t* ELFLoadAddr, void** KernelLoadAddr) {
    Entry* entry = OpenFile(path, dev);
    if (!entry) {
        printf("Kernel file not found!\n");
        return;
    }
    ReadFile(entry, ELFLoadAddr, dev);

    ELF_Header* header = (ELF_Header*)ELFLoadAddr;
    
    int check = 1;
    check = check & (header->Magic == ELF_MAGIC);
    check = check & (header->Arch == ELF_HEADER_64_BIT);
    check = check & (header->EndianType == ELF_HEADER_LITTLE_ENDIAN);
    check = check & (header->HeaderVersion == ELF_HEADER_VERSION);
    check = check & (header->Type == ELF_TYPE_EXECUTABLE);
    check = check & (header->InstructionSet == ELF_INSTRUCTIONSET_X86_64);
    check = check & (header->ELF_Version == ELF_VERSION);
    if (!check) {
        printf("--> <*ERR*> Invalid ELF!\n");
        return;
    }

    *KernelLoadAddr = (void*) header->ProgramEntryOffset;
    ELF_ProgramHeader* prg_header = (ELF_ProgramHeader*) ((uint64_t)ELFLoadAddr + (uint64_t)header->ProgramHeaderTableOffset);
    
    uint32_t program_table_entry_num = header->ProgramHeaderEntryNum;
    uint32_t program_table_total_size = header->ProgramHeaderEntrySize * program_table_entry_num;
    uint32_t program_table_entry_size = header->ProgramHeaderEntrySize;

    for (int i = 0;i < program_table_entry_num;i++) {
        // printf("%d\n", prg_header->SegmentType);
        if (prg_header->SegmentType != SEGEMENT_TYPE_LOAD) {
            continue;
        }
        uint8_t* vAddr = (uint8_t*) prg_header->SegmentVaddr;
        memset(vAddr, 0, prg_header->SegmentMemorySize);
        memcpy(vAddr, (uint64_t*) ((uint64_t)ELFLoadAddr + (uint64_t)prg_header->SegmentOffset), prg_header->SegmentFileSize);
        printf("--> [ELF]: copied Program No: %d, from: %p to vAddr: %p Size: %lx \n", i, \
                (uint64_t*) ((uint64_t)ELFLoadAddr + (uint64_t)prg_header->SegmentOffset), vAddr, prg_header->SegmentFileSize);
        prg_header += (program_table_entry_size);
    }

    printf("--> Kernel.elf loaded at Virtual Address: %p\n", *KernelLoadAddr);
    CloseFile(entry);
}
