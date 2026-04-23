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
#include <video/vbe.h>


uint64_t calculate_mem(uint16_t memRegionCount);
void set_gate_64(int index, uint64_t base, uint32_t limit, uint8_t flags, uint8_t access);

uint32_t* KernelLoadAddr;
uint32_t* ELFLoadAddr = (uint32_t*) 0x30000; // Free memory
BootParams* boot_params = (BootParams*) 0x60000;

typedef void (*Kernel)(GDT64_Descriptor* gdt_desc);
MemoryInfo g_mem_info;

GDT64_Descriptor g_gdt64_desc;
GDTEntry g_gdt64[3];

extern vbe_mode_info_structure vmis;
extern PSFU_Header psfu_header;
EDID edid;


int __attribute__((cdecl)) main(uint32_t drive_num, vbe_info_structure* vbe) {
    // Initialize MLFS+ with BIOS   (I'll use drivers for ATA, AHCI and other in kernel)
    MLFS_init(drive_num);

    VESA_init(&edid, drive_num);
    get_VESA_modes(vbe);
    change_VESA_mode();

    // Get memory map
    uint16_t memRegionCount = GetMemoryMap(&g_mem_info);
    uint32_t memSize = calculate_mem(memRegionCount);
    printf("--> Total usable memory: %u MB\n", memSize);

    // Load the kernel with beautiful MLFS+
    LoadKernelELF("/kernel.elf", drive_num, ELFLoadAddr, (void**) &KernelLoadAddr);

    // ISR, IDT, GDT for bootloader
    GDT_Init();
    IDT_Init();
    ISR_Init();
    printf("--> GDT & IDT & ISR Initialized\n");

    // CPU Identification
    char vendor[13];
    get_cpu_vendor(vendor);
    vendor[12] = '\0';
    printf("--> Cpu Vendor: '%s'\n",vendor);
    CPU_FEAT features;
    get_cpu_features(&features);
    list_cpu_features(&features);   
    
    if (!check_long_mode()) {
        printf("##### > 64 bit long mode is not supported!\n");
        return 0;
    }

    // Check for ahci
    // HBA_MEM_REGS* hba_mem = find_ahci_controllers();

    // Initializing paging
    Paging_Init(vmis.framebuffer, (vmis.width * vmis.height * (vmis.bpp/8)));
    printf("--> IA32e Paging is Initialized\n");

    // Setting up 64 bit GDT for LM
    set_gate_64(0, 0, 0, 0, 0);
    set_gate_64(1, 0, 0xFFFFF, 0xA0, 0x9A);
    set_gate_64(2, 0, 0xFFFFF, 0xC0, 0x92);

    g_gdt64_desc.Base = (uint64_t*) g_gdt64;
    g_gdt64_desc.limit = (sizeof(g_gdt64) - 1);

    memcpy(&(boot_params->mem_info), &g_mem_info, sizeof(MemoryInfo));
    memcpy(&(boot_params->vmis), &vmis, sizeof(vbe_mode_info_structure));
    memcpy(&(boot_params->psfu_header), &psfu_header, sizeof(PSFU_Header));

    Kernel Kmain = (Kernel) KernelLoadAddr;
    Kmain(&g_gdt64_desc);
    return 0;
}

uint64_t calculate_mem(uint16_t memRegionCount) {
    uint64_t total = 0;
    for(int i = 0;i < memRegionCount;i++) {
        if(g_mem_info.map[i].Type == 1)
            total += g_mem_info.map[i].Length;
        // printf("%llp\t%llp\t%p\n", g_mem_info.map[i].Base, g_mem_info.map[i].Length, g_mem_info.map[i].Type);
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
