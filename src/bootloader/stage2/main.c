#include <stdint.h>
#include <stdio.h>
#include <fs/mlfs.h>
#include <memdetect.h>
#include <bootparams.h>
#include <disk/ahci/ahci.h>
#include <x86/gdt.h>
#include <x86/idt.h>
#include <x86/isr.h>
#include <cpu/cpu.h>
#include <paging/paging.h>
#include <elf/elf.h>
#include <memory.h>

uint64_t print_memMap(uint16_t memRegionCount);
void set_gate_64(int index, uint64_t base, uint32_t limit, uint8_t flags, uint8_t access);

uint32_t* KernelLoadAddr;
uint32_t* ELFLoadAddr = (uint32_t*) 0x30000; // Free memory
BootParams* boot_params = (BootParams*) 0x50000;

typedef void (*Kernel)(GDT64_Descriptor* gdt_desc);
MemoryInfo g_mem_info;
device g_dev;

GDT64_Descriptor g_gdt64_desc;
GDTEntry g_gdt64[3];

int main() {
    // Clear the screen
    clearScr();

    // Get memory map
    uint16_t memRegionCount = GetMemoryMap(&g_mem_info);
    uint32_t memSize = print_memMap(memRegionCount);
    printf("--> Total usable memory: %u MB\n", memSize);

    // CPU Identification
    char vendor[12];
    get_cpu_vendor(vendor);
    printf("--> Cpu Vendor: '%s'\n",vendor);
    CPU_FEAT features;
    get_cpu_features(&features);
    list_cpu_features(&features);   
    
    if (!check_long_mode()) {
        printf("##### > 64 bit long mode is not supported!\n");
        return 0;
    }
    // Check for ahci
    HBA_MEM_REGS* hba_mem = find_ahci_controllers();

    MLFS_init(&g_dev);

    // ISR, IDT, GDT for bootloader
    GDT_Init();
    IDT_Init();
    ISR_Init();
    printf("--> GDT & IDT & ISR Initialized\n");


    // Initializing paging
    Paging_Init();
    printf("--> IA32e Paging is Initialized\n");

    // Setting up 64 bit GDT for LM
    set_gate_64(0, 0, 0, 0, 0);
    set_gate_64(1, 0, 0xFFFFF, 0xA0, 0x9A);
    set_gate_64(2, 0, 0xFFFFF, 0xC0, 0x92);

    g_gdt64_desc.Base = (uint64_t*) g_gdt64;
    g_gdt64_desc.limit = (sizeof(g_gdt64) - 1);

    // Load the kernel with beautiful MLFS+
    LoadKernelELF("/kernel.elf", &g_dev, ELFLoadAddr, (void**) &KernelLoadAddr);

    memcpy(&boot_params->dev, &g_dev, sizeof(g_dev));
    memcpy(&boot_params->mem_info, &g_mem_info, sizeof(g_mem_info));
    Kernel Kmain = (Kernel) KernelLoadAddr;
    Kmain(&g_gdt64_desc);
    return 0;
}

uint64_t print_memMap(uint16_t memRegionCount) {
    uint64_t total = 0;
    for(int i = 0;i < memRegionCount;i++) {
        if(g_mem_info.map[i].Type == 1)
            total += g_mem_info.map[i].Length;
        printf("%llp\t%llp\t%p\n", g_mem_info.map[i].Base, g_mem_info.map[i].Length, g_mem_info.map[i].Type);
    }
    return (total / 0x100000 + 1);
}

void set_gate_64(int index, uint64_t base, uint32_t limit, uint8_t flags, uint8_t access) {
    g_gdt64[index].LimitLow = (limit & 0xFFFF);
    g_gdt64[index].BaseLow = (base & 0xFFFF);
    g_gdt64[index].BaseMiddle = ((base >> 16) & 0xFF);
    g_gdt64[index].AccessBytes = access;
    g_gdt64[index].LimitHi_Flags = (((limit >> 16) & 0xF) | (flags & 0xF0));
    g_gdt64[index].BaseHi = ((base >> 24) & 0xFF);
}
