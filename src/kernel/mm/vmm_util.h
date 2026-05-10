#pragma once
#include <stdint.h>
#include <stddef.h>

#define PAGE_SIZE 0x1000
#define ADDR_MASK 0x0000FFFFFFFFF000ULL
#define ENTRIES_PER_PAGE 512
#define ENTRY_SIZE 8

#define PT_PRESENT          1 << 0
#define PT_READ_WRITE       1 << 1
#define PT_PWT              1 << 2
#define PT_PCD              1 << 3

void* v2p (void* vaddr, uint64_t* pml4);

#define get_pml4(vaddr) (((uint64_t)vaddr >> 39) & 0x1FF);
#define get_pdp(vaddr) (((uint64_t)vaddr >> 30) & 0x1FF);
#define get_pd(vaddr) (((uint64_t)vaddr >> 21) & 0x1FF);
#define get_pt(vaddr) (((uint64_t)vaddr >> 12) & 0x1FF);
void invlpg(void* vaddr);
void invlpgs (void* vaddr, size_t pg_count);
void* p2v (void* paddr);
