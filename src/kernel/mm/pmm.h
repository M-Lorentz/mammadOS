#pragma once
#include <stddef.h>
#include <stdint.h>
#include <memdetect.h>

#define PAGE_SIZE                   0x1000
#define PAGE_PER_BLOCK              0x400
#define MAX_FREE_BLOCK_NUM          0x200

// typedef uint8_t mmem_block_desc;

typedef struct {
    uint16_t base;
    uint16_t size;
    uint16_t prev;
}__attribute__((packed)) allocated_block;

typedef struct {
    uint16_t base;
    uint16_t size;
} __attribute__((packed)) free_block;

typedef struct {
    uint16_t biggest_free_block_size;               // biggest contiguous block size
    uint16_t biggest_free_block_index;
    uint16_t smallest_free_block_size;
    uint16_t smallest_free_block_index;
    uint16_t last_allocated_block_index;
} __attribute__((packed)) block_entry_table;


void pmm_init (MemoryInfo* mem_info);
void* pmm_alloc (size_t block_num);
void pmm_free (void* addr);
void print_frees ();
