ENTRY(k_entry)
OUTPUT_FORMAT(elf64-x86-64)
OUTPUT_ARCH(i386:x86-64)
kernel_phys = 0x200000;
trmapoline_off = 0x100000;
kernel_off = 0xffffffffC0000000;

SECTIONS
{
    . = trmapoline_off;

    .entry : {
        __entry_start = .;
        *(.entry)
    }
    
    . = kernel_phys;
    . += kernel_off;
    kernel_start = .;
    kernel_start_phys = . - kernel_off;

    .text ALIGN(4K) : AT(ADDR(.text) - kernel_off) {
        __text_start = .;
        *(.text)
    }

    .data ALIGN(4K) : AT(ADDR(.data) - kernel_off) {
        __data_start = .;
        *(.data)
    }

    .rodata ALIGN(4K) : AT(ADDR(.rodata) - kernel_off) {
        __rodata_start = .;
        *(.rodata)
    }

    .bss ALIGN(4K) : AT(ADDR(.bss) - kernel_off) {
        __bss_start = .;
        *(COMMON)
        *(.bss)
    }
    . = ALIGN(4K);
    
    kernel_end = .;
    kernel_end_phys = . - kernel_off;
}
