#pragma once

// MLFS headers
#define ROOT_ENTRIES_ADDR    0x40000
#define BOOT_HEADER_ADDR     0x40200

// Kernel ELF Load Address
#define KERNEL_ELF_ADDR      0x40400

// Boot parameters
#define BOOT_PARAMS_ADDR     0x70000

// PSF font buffer
#define GLYPH_DATA_ADDR      0x71000

// paging and vesa memory map
#define PML4T_ADDR           0x108000
#define fb_PT_ADDR           0x109000

