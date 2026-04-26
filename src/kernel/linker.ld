ENTRY(k_entry)
OUTPUT_FORMAT(elf64-x86-64)
OUTPUT_ARCH(i386:x86-64)
phys = 0x100000;

SECTIONS
{
    . = phys;

    .entry : {
        __entry_start = .;
        *(.entry)
    }

    .text : {
        __text_start = .;
        *(.text)
    }

    .data : {
        __data_start = .;
        *(.data)
    }

    .rodata : {
        __rodata_start = .;
        *(.rodata)
    }

    .bss : {
        __bss_start = .;
        *(COMMON)
        *(.bss)
        . = ALIGN(16);
    }
    
    __end = .;
}
