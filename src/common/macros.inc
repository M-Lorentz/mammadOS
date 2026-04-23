extern NMI_enable
extern NMI_disable

%macro LinearToSegOffset 4

    mov %3, %1
    shr %3, 4
    mov %2, %4
    mov %3, %1
    and %3, 0xf

%endmacro

idt_real:
	dw 0x3ff		; 256 entries, 4b each = 1K
	dd 0

%macro RMode 0
    [bits 32]
    cli

    call NMI_disable

    jmp dword 18h:.pmode16

.pmode16:
    [bits 16]
    mov ax, 0x20
    mov ds, ax
    mov es, ax
    mov ss, ax

    lidt [idt_real]

    mov eax, cr0
    and eax, ~1
    mov cr0, eax

    jmp dword 00h:.rmode

.rmode:
    mov ax, 0
    mov ds, ax
    mov ss, ax
    mov es, ax

    sti

%endmacro

%macro PMode 0
    cli

    mov eax, cr0
    or eax, 1
    mov cr0, eax

    jmp dword 08h:.pmode

.pmode:
    [bits 32]
    
    mov ax, 0x10
    mov es, ax
    mov ds, ax
    mov ss, ax

    call NMI_enable

%endmacro
