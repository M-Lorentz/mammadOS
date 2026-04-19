#include "paging.h"
#include <memory.h>
#include <stdio.h>

uint64_t* PML4T = (uint64_t*) 0x10000;
uint64_t* PDPT = (uint64_t*) 0x12000;
uint64_t* PDT = (uint64_t*) 0x13000;
uint64_t* PT = (uint64_t*) 0x14000;

void Paging_Init() {
    if(!check_A20()) {
        printf("--> [Error] A20 is not enabled!\n");
        return;
    }

    memset(PML4T, 0, PAGE_SIZE);    // Clear the tables
    memset(PDPT, 0, PAGE_SIZE);    // Clear the tables
    memset(PDT, 0, PAGE_SIZE);    // Clear the tables
    memset(PT, 0, PAGE_SIZE);    // Clear the tables

    // Map page tables
    PML4T[0] = ((uint64_t) PDPT & ADDR_MASK) | PT_READ_WRITE | PT_PRESENT;
    PDPT[0] = ((uint64_t) PDT & ADDR_MASK) | PT_READ_WRITE | PT_PRESENT;
    PDT[0] = ((uint64_t) PT & ADDR_MASK) | PT_READ_WRITE | PT_PRESENT;

    // Fill the first page table for first 2 MiB
    // for (int i = 0;i < 1;i++) {
    for (int j = 0;j < ENTRIES_PER_PAGE;j++) {
        PT[j] = (j * PAGE_SIZE) | PT_PRESENT | PT_READ_WRITE;
    }
    // }

    // Finnaly set LME and enable paging
    load_mpl4t_addr(PML4T);     // Load the Page Map Level 4 Table into cr3
    enable_PAE();
    set_LME();
    // enable_Paging();
}
