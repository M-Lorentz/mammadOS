#pragma once
#include <stdint.h>

#define PAGE_SIZE 0x1000
#define ADDR_MASK 0x000FFFFFFFFFF000ULL
#define ENTRIES_PER_PAGE 512
#define ENTRY_SIZE 8

#define PT_PRESENT          1 << 0
#define PT_READ_WRITE       1 << 1
#define PT_PWT              1 << 2
#define PT_PCD              1 << 3

typedef uint64_t PT_ENTRY;

int __attribute__((cdecl)) check_A20();
void __attribute__((cdecl)) load_mpl4t_addr(void* mpl4t_addr);
void __attribute__((cdecl)) set_pt(void* table, void* addr, uint8_t flags);
void __attribute__((cdecl)) enable_PAE();
void __attribute__((cdecl)) set_LME();
void __attribute__((cdecl)) enable_Paging();
void Paging_Init(uint32_t fb, uint32_t fb_size);
uint32_t* V2P (uint64_t vaddr);
