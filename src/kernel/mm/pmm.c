#include "pmm.h"
#include "vmm_util.h"
#include <video/vbe.h>
#include <stdint.h>
#include <memory.h>
#include <stdbool.h>
#include <macros/macros.h>
#include <memdef.h>

// I'm sure there won't be more than 8 usable memory regions (bigger than 4MB)
#define MAX_USABLE_MEM_REGION 8

// variables which contain data for each memory usable region
block_entry_table* entries_array[MAX_USABLE_MEM_REGION];
void* mem_array[MAX_USABLE_MEM_REGION];
allocated_block* allocated_blocks_base_array[MAX_USABLE_MEM_REGION];
free_block* free_blocks_base_array[MAX_USABLE_MEM_REGION];
uint32_t TOTAL_ENTRIES_ARRAY[MAX_USABLE_MEM_REGION];
uint32_t MEGS_ARRAY[MAX_USABLE_MEM_REGION];

// temporary variables for function use
block_entry_table* entries;
void* mem;
allocated_block* allocated_blocks_base;
free_block* free_blocks_base;
uint64_t TOTAL_ENTRIES;
uint64_t MEGS;

extern void kernel_end_phys;
extern void kernel_end;

void init_table (int region);
void* pmm_alloc_from_region (size_t page_num, int region);
void pmm_free_from_region (void* addr, int region);
void* pmm_alloc_one_from_region (int region);

// auxilary functions for initializing and using pmm
void set_mem_vars (int region) {
    entries = entries_array[region];
    mem = mem_array[region];
    allocated_blocks_base = allocated_blocks_base_array[region];
    free_blocks_base = free_blocks_base_array[region];
    TOTAL_ENTRIES = TOTAL_ENTRIES_ARRAY[region];
    MEGS = MEGS_ARRAY[region];
}

void save_mem_vars (int region) {
    entries_array[region] = entries;
    mem_array[region] = mem;
    allocated_blocks_base_array[region] = allocated_blocks_base;
    free_blocks_base_array[region] = free_blocks_base;
    TOTAL_ENTRIES_ARRAY[region] = TOTAL_ENTRIES;
    MEGS_ARRAY[region] = MEGS;
}

// this function is only for initializing pmm for each memory region and should never be called outside this code
void map_addr_for_pmm (void* vaddr, void* paddr, size_t region_size, uint64_t* pml4) {
    uint16_t pml4_index = get_pml4(vaddr);
    uint16_t pdp_index = get_pdp(vaddr);
    uint16_t pd_index = get_pd(vaddr);
    uint16_t pt_index = get_pt(vaddr);
    uint32_t required_tables = (((region_size / 0x400000) * sizeof(block_entry_table) + PAGE_SIZE - 1)/ PAGE_SIZE)
                                + (((region_size / 0x400000) * PAGE_PER_BLOCK * sizeof(allocated_block) + PAGE_SIZE - 1) / PAGE_SIZE)
                                + (((region_size / 0x400000) * MAX_FREE_BLOCK_NUM * sizeof(free_block) + PAGE_SIZE - 1) / PAGE_SIZE);
    uint32_t required_dirs = ((required_tables + ENTRIES_PER_PAGE - 1) / ENTRIES_PER_PAGE);
    uint64_t* pdpt;
    uint64_t* pdt;
    uint64_t* pt;

    pdpt = (uint64_t*) (pml4[pml4_index] & ADDR_MASK);
    pdt = (uint64_t*) p2v(pmm_alloc(1));
    pt = (uint64_t*) p2v(pmm_alloc(required_dirs));
    memset(pdt, 0, PAGE_SIZE);
    memset(pt, 0, PAGE_SIZE * required_dirs);

    pdpt[pdp_index] = ((uint64_t) v2p(pdt, pml4)) | PT_PRESENT | PT_READ_WRITE;

    for (uint32_t i = 0;i < required_dirs;i++) {
        pdt[pd_index + i] = (((uint64_t) v2p(pt, pml4) + i * PAGE_SIZE)) | PT_PRESENT | PT_READ_WRITE;
    }

    for (uint32_t i = 0;i < required_dirs;i++) {
        for (int j = 0;j < ENTRIES_PER_PAGE;j++) {
            ((uint64_t*) ((uint64_t) pt + (i * PAGE_SIZE))) [pt_index + j] = ((((uint64_t) paddr + 
                    (j * PAGE_SIZE) + (i * ENTRIES_PER_PAGE * PAGE_SIZE)) & ADDR_MASK) | PT_PRESENT | PT_READ_WRITE);
        }
    }
    invlpgs(vaddr, required_tables);
}

void pmm_init (MemoryInfo* mem_info) {
    // we won't use first usable memory region since it's too small
    // I only care about memor blocks bigger than 4MB
    // if entry contains kernel code, `mem` will be kernel_end_phys
    int j = 0;
    for (int i = 0;i < mem_info->region_count;i++) {
        if (mem_info->map[i].type == MEM_USABLE && mem_info->map[i].length >= PAGE_PER_BLOCK * PAGE_SIZE) {
            if (mem_info->map[i].base <= (uint64_t)&kernel_end_phys &&
                    mem_info->map[i].base + mem_info->map[i].length > (uint64_t)&kernel_end_phys) {
                entries_array[j] = mem_array[j] = &kernel_end;
                MEGS_ARRAY[j] = (mem_info->map[i].length - ((uint64_t)&kernel_end_phys - (uint64_t)mem_info->map[i].base)) / 0x400000;
                TOTAL_ENTRIES_ARRAY[j] = MEGS_ARRAY[j]/4;
            } else {
                entries_array[j] = mem_array[j] = (void*) p2v((void*)mem_info->map[i].base);
                MEGS_ARRAY[j] = mem_info->map[i].length / 0x400000;
                TOTAL_ENTRIES_ARRAY[j] = MEGS_ARRAY[j]/4;
                map_addr_for_pmm((void*) mem_array[j], (void*) mem_info->map[i].base, mem_info->map[i].length, (uint64_t*) PML4T_ADDR);
            }
            init_table(j);
            j++;
        }
    }
}

void init_table (int region) {
    set_mem_vars(region);
    printf("[region %d]\nmemory start: %llp\t", region, mem);

    // fill the 4MB entry blocks
    for (int i = 0;i < TOTAL_ENTRIES;i++) {
        entries[i].biggest_free_block_size = 0x400;
        entries[i].biggest_free_block_index = 0;
        entries[i].smallest_free_block_size = 0x400;
        entries[i].smallest_free_block_index = 0;
        entries[i].last_allocated_block_index = 0;
        mem += sizeof(block_entry_table);
    }

    // align mem
    mem = ALIGN_UP(mem, PAGE_SIZE);

    // now we'll dedicate some pages for allocated_blocks and free_blocks

    // setting up allocated_blocks
    allocated_blocks_base = mem;
    memset(allocated_blocks_base, 0, PAGE_PER_BLOCK * sizeof(allocated_block) * TOTAL_ENTRIES);
    mem += PAGE_PER_BLOCK * sizeof(allocated_block) * TOTAL_ENTRIES;
    mem = ALIGN_UP(mem, PAGE_SIZE);
    printf("allocated_blocks_end: %llp\t", mem);

    // setting up free_blocks
    free_blocks_base = mem;
    memset(free_blocks_base, 0, MAX_FREE_BLOCK_NUM * sizeof(free_block) * TOTAL_ENTRIES);
    for (int i = 0;i < TOTAL_ENTRIES;i++) {
        (free_blocks_base + i * MAX_FREE_BLOCK_NUM)[0].size = 0x400;
    }
    mem += MAX_FREE_BLOCK_NUM * sizeof(free_block) * TOTAL_ENTRIES;
    mem = ALIGN_UP(mem, PAGE_SIZE);
    printf("free_blocks_end: %llp\n", mem);

    save_mem_vars(region);
}

void* pmm_alloc (size_t page_num) {
    int region = 0;
    void* addr;
    while (MEGS_ARRAY[region] != 0) {
        switch (page_num) {
            case 0:
                printf("Asked for 0 page allocation?\n");
                return NULL;

            case 1:
                addr = pmm_alloc_one_from_region(region);
                if (addr == NULL) {
                    region++;
                    continue;
                }    
                return addr;
            default:
                addr = pmm_alloc_from_region(page_num, region);
                if (addr == NULL) {
                    region++;
                    continue;
                }
                return addr;
        }
    }
    return NULL;
}

void pmm_free (void* addr) {
    int region = 0;
    addr = p2v(addr);
    while (MEGS_ARRAY[region] != 0) {
        if (addr >= mem_array[region] && addr <= (mem_array[region] + MEGS_ARRAY[region] * 0x100000)) {
            pmm_free_from_region (addr, region);
            return;
        }
        region++;
    }
    printf("address : %llp isn't in any usable memory region\n", addr);
}

void* pmm_alloc_one_from_region (int region) {
    set_mem_vars(region);

    int16_t entry = -1;
    uint16_t base;
    int i;

    // iterating over 4MB entries to see if there is a free memory chunk bigger than memory size that we want
    for (i = 0;i < TOTAL_ENTRIES;i++) {
        if (entries[i].smallest_free_block_size > 0) {
            entry = i;
            break;
        }
    }

    // out of 'contiguous' memory?
    if (entry < 0) {
        printf("No more memory available!\n");
        save_mem_vars(region);
        return NULL;
    }
    
    // setting up each free and allocated tables
    free_block* free_block_entry = (void*) free_blocks_base + entry * MAX_FREE_BLOCK_NUM * sizeof(free_block);
    allocated_block* allocated_block_entry = (void*) allocated_blocks_base + entry * PAGE_PER_BLOCK * sizeof(allocated_block);

    // we know were is our free block since we have saved it in 4MB entry table
    int fbe_index = entries[entry].smallest_free_block_index;
    base = free_block_entry[fbe_index].base;

    // decrease size of the free block, if the size is zeroed then it is automaticaly a not-used free_block_entry
    // and decrease the biggest free memory size in the entry table
    free_block_entry[fbe_index].size --;
    entries[entry].smallest_free_block_size --;
    if (entries[entry].smallest_free_block_index == entries[entry].biggest_free_block_index)
        entries[entry].biggest_free_block_size --;

    // add the base
    free_block_entry[fbe_index].base ++;

    // now we find an empty entry to save the allocated memory chunk info
    // we have saved last_allocated_block_index in entry table so we start searching for not-used allocated_block 
    // if we couldn't find, then reset i to zero and start searching
    i = entries[entry].last_allocated_block_index;
    while (allocated_block_entry[i].size != 0) {
        if (i >= 1024) {
            i = 0;
            continue;
        }
        i++;
    }

    // now that we've found a not-used allocated_block, fill metadata for allocated chunk
    allocated_block_entry[i].base = base;
    allocated_block_entry[i].size = 1;

    // save the previous allocated block to faster freeing operations
    // this way we can search through a chain to find allocated_block we want, faster
    allocated_block_entry[i].prev = entries[entry].last_allocated_block_index;

    // now set the last_allocated_block_index to current allocated_block
    entries[entry].last_allocated_block_index = i;

    // calculate the address and return
    // each entry is 4MB and base is PAGE index for a 4MB entry
    save_mem_vars(region);
    return ((v2p(mem, (void*) PML4T_ADDR) + entry * (4 * 1024 * 1024) + PAGE_SIZE * base));
}

void* pmm_alloc_from_region (size_t block_num, int region) {
    set_mem_vars(region);
    int16_t entry = -1;
    uint16_t base;

    // iterating over 4MB entries to see if there is a free memory chunk bigger than memory size that we want
    for (int i = 0;i < TOTAL_ENTRIES;i++) {
        if (entries[i].biggest_free_block_size >= block_num) {
            entry = i;
            break;
        }
    }

    // out of 'contiguous' memory?
    if (entry < 0) {
        printf("no more contiguous memory available!\n");
        save_mem_vars(region);
        return NULL;
    }

    // setting up each free and allocated tables
    free_block* free_block_entry = (void*) free_blocks_base + entry * MAX_FREE_BLOCK_NUM * sizeof(free_block);
    allocated_block* allocated_block_entry = (void*) allocated_blocks_base + entry * PAGE_PER_BLOCK * sizeof(allocated_block);

    // we know were is our free block since we have saved it in 4MB entry table
    int fbe_index = entries[entry].biggest_free_block_index;
    base = free_block_entry[fbe_index].base;

    // decrease size of the free block
    free_block_entry[fbe_index].size -= block_num;

    // if it's no longer the biggest memory chunk then find the biggest memory chunk and set it as the biggest
    int i = 0;
    bool larger_found = false;
    while (free_block_entry[i].size != 0) {
        if (free_block_entry[i].size > free_block_entry[fbe_index].size) {
            entries[entry].biggest_free_block_index = i;
            entries[entry].biggest_free_block_size = free_block_entry[i].size;
            larger_found = true;
            break;
        }
        i++;
    }

    // if current free block is still biggest, decrease the biggest free memory size in the entry table
    if (!larger_found) {
        entries[entry].biggest_free_block_size -= block_num;
        if (entries[entry].smallest_free_block_index == entries[entry].biggest_free_block_index)
            entries[entry].smallest_free_block_size -= block_num;
    }

    // if we have used all the free memory chunk then remove that entry from table
    // otherwise just increase the base of that entry by the size that we've allocated
    if (free_block_entry[fbe_index].size == 0)
        free_block_entry[fbe_index].base = 0;
    else
        free_block_entry[fbe_index].base += block_num;

    // now we find an empty entry to save the allocated memory chunk info
    // we have saved last_allocated_block_index in entry table so we start searching for not-used allocated_block 
    // if we couldn't find, then reset i to zero and start searching
    i = entries[entry].last_allocated_block_index;
    while (allocated_block_entry[i].size != 0) {
        if (i >= 1024) {
            i = 0;
            continue;
        }
        i++;
    }

    // now that we've found a not-used allocated_block, fill metadata for allocated chunk
    allocated_block_entry[i].base = base;
    allocated_block_entry[i].size = block_num;

    // save the previous allocated block to faster freeing operations
    // this way we can search through a chain to find allocated_block we want, faster
    allocated_block_entry[i].prev = entries[entry].last_allocated_block_index;

    // now set the last_allocated_block_index to current allocated_block
    entries[entry].last_allocated_block_index = i;

    // calculate the address and return
    // each entry is 4MB and base is PAGE index for a 4MB entry
    save_mem_vars(region);
    return (v2p(mem, (void*) PML4T_ADDR) + entry * (4 * 1024 * 1024) + PAGE_SIZE * base);
}

void pmm_free_from_region (void* addr, int region) {
    set_mem_vars(region);
    //
    // first 22 bits show the base * PAGE_SIZE
    // rest of the bits are entry number
    // 

    uint16_t entry = ((uintptr_t)addr - (uintptr_t)mem) >> 22;
    uint16_t base = (((uintptr_t)addr - (uintptr_t)mem) & (0x400000 - 1)) / PAGE_SIZE;
    uint16_t size;
    bool found = false;

    // setup freed and allocated tables
    free_block* free_block_entry = (void*) free_blocks_base + entry * MAX_FREE_BLOCK_NUM * sizeof(free_block);
    allocated_block* allocated_block_entry = (void*) allocated_blocks_base + entry * PAGE_PER_BLOCK * sizeof(allocated_block);

    // search through allocated_block chain and find the one we want
    // save its size to handle free_blocks and remove it
    // and fix the chain by pointing next allocated_block to previous allocated_block
    int i = entries[entry].last_allocated_block_index;
    int i_next = i;
    for (int j = 0; j < PAGE_PER_BLOCK;j++) {
        if (allocated_block_entry[i].base == base) {
            size = allocated_block_entry[i].size;

            // if it is the last allocated block, we change last_allocated_block_index of entry to the previouslly allocated block
            // otherwise we point the next block to the previous block (removing the current block)
            if (i == entries[entry].last_allocated_block_index)
                entries[entry].last_allocated_block_index = allocated_block_entry[i].prev;
            else
                allocated_block_entry[i_next].prev = allocated_block_entry[i].prev;

            // zero out the size and base (actually making it free to be used for another allocation)
            allocated_block_entry[i].size = 0;
            allocated_block_entry[i].base = 0;

            found = true;
            break;
        }
        i_next = i;
        i = allocated_block_entry[i].prev;
    }

    // not allocated?
    if (!found) {
        printf("address : %llp , has not been allocted yet!\n", addr);
        save_mem_vars(region);
        return;
    }

    // now iterate over free memory chunks to add a free block or merge it with neighbors if they exist
    i = 0;
    int prev_free = -1;
    int next_free = -1;
    while (free_block_entry[i].size != 0) {
        // First we check to see if we can merge it to neighbors
        // if there are any neighbors, the lower index one will be set to the overall merged free block
        // thus we don't even need to make a new free_block_entry
        if (free_block_entry[i].base + free_block_entry[i].size == base) {
            if (next_free < 0) {
                free_block_entry[i].size += size;
                prev_free = i;
            } else {
                free_block_entry[next_free].base = free_block_entry[i].base;
                free_block_entry[next_free].size += free_block_entry[i].size;
                free_block_entry[i].base = 0;
                free_block_entry[i].size = 0;
                break;
            }
        }
        else if (base + size == free_block_entry[i].base) {
            if (prev_free < 0) {
                free_block_entry[i].base = base;
                free_block_entry[i].size += size;
                next_free = i;
            } else {
                free_block_entry[prev_free].size += free_block_entry[i].size;
                free_block_entry[i].base = 0;
                free_block_entry[i].size = 0;
                break;
            }
        }

        i++;
    }

    // if no neighbors were found, then just make new free_block_entry
    if (prev_free < 0 && next_free < 0) {

        free_block_entry[i].base = base;
        free_block_entry[i].size = size;

        if (size > entries[entry].biggest_free_block_size) {
            entries[entry].biggest_free_block_index = base;
            entries[entry].biggest_free_block_size = size;
        } else if (size < entries[entry].smallest_free_block_size) {
            entries[entry].smallest_free_block_index = base;
            entries[entry].smallest_free_block_size = size;
        }

    } else if (prev_free < 0 && next_free >= 0) {

        if (free_block_entry[next_free].size > entries[entry].biggest_free_block_size) {
            entries[entry].biggest_free_block_index = next_free;
            entries[entry].biggest_free_block_size = free_block_entry[next_free].size;
        } else if (free_block_entry[next_free].size < entries[entry].smallest_free_block_size) {
            entries[entry].smallest_free_block_index = next_free;
            entries[entry].smallest_free_block_size = free_block_entry[next_free].size;
        }

    } else if (prev_free >= 0 && next_free < 0) {

        if (free_block_entry[prev_free].size > entries[entry].biggest_free_block_size) {
            entries[entry].biggest_free_block_index = prev_free;
            entries[entry].biggest_free_block_size = free_block_entry[prev_free].size;
        } else if (free_block_entry[prev_free].size < entries[entry].smallest_free_block_size) {
            entries[entry].smallest_free_block_index = prev_free;
            entries[entry].smallest_free_block_size = free_block_entry[prev_free].size;
        }

    } else {  // if there was two neighbers, the smaller index neighber will be set as the merged free block

        if (free_block_entry[MIN(next_free, prev_free)].size > entries[entry].biggest_free_block_size) {
            entries[entry].biggest_free_block_index = MIN(next_free, prev_free);
            entries[entry].biggest_free_block_size = free_block_entry[MIN(next_free, prev_free)].size;
        } else if (free_block_entry[MIN(next_free, prev_free)].size < entries[entry].smallest_free_block_size) {
            entries[entry].smallest_free_block_index = MIN(next_free, prev_free);
            entries[entry].smallest_free_block_size = free_block_entry[MIN(next_free, prev_free)].size;
        }

    }
}

void print_frees () {
    int i = 0;
    while(free_blocks_base_array[0][i].size != 0) {
        printf("base: %hu, size: %hu\n", free_blocks_base_array[0][i].base, free_blocks_base_array[0][i].size);
        i++;
    }
}
