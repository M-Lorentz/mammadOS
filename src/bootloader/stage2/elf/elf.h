#pragma once

#include <stdint.h>
#include <fs/mlfs.h>

#define ELF_MAGIC 0x464C457F //0x7F - "ELF"
#define ELF_HEADER_64_BIT 2
#define ELF_HEADER_LITTLE_ENDIAN 1
#define ELF_HEADER_VERSION 1

#define ELF_TYPE_RELOCATABLE 1
#define ELF_TYPE_EXECUTABLE 2
#define ELF_TYPE_SHARED 3
#define ELF_TYPE_CORE 4

#define ELF_INSTRUCTIONSET_X86_64 0x3E  // I only support 64 bit

#define ELF_VERSION 1

#define SEGEMENT_TYPE_LOAD 1


typedef struct {
    uint32_t Magic;
    uint8_t Arch;
    uint8_t EndianType;
    uint8_t HeaderVersion;
    uint8_t ABI;
    uint8_t Padding[8];
    uint16_t Type;
    uint16_t InstructionSet;
    uint32_t ELF_Version;
    uint64_t ProgramEntryOffset;
    uint64_t ProgramHeaderTableOffset;
    uint64_t SectionHeaderTableOffset;
    uint32_t Flags;
    uint16_t ELF_HeaderSize;
    uint16_t ProgramHeaderEntrySize;
    uint16_t ProgramHeaderEntryNum;
    uint16_t SectionHeaderEntrySize;
    uint16_t SectionHeaderEntryNum;
    uint16_t SectionIndex;
} __attribute__((packed)) ELF_Header;

typedef struct {
    uint32_t SegmentType;
    uint32_t Flags;
    uint64_t SegmentOffset;
    uint64_t SegmentVaddr;
    uint64_t SegmentPaddr;
    uint64_t SegmentFileSize;
    uint64_t SegmentMemorySize;
    uint64_t Align;
} __attribute__((packed)) ELF_ProgramHeader;

void LoadKernelELF(char* path, uint8_t drive_num, uint32_t* ELFLoadAddr, void** KernelLoadAddr);
