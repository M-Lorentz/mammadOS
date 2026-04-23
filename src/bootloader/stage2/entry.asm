[bits 16]

section .entry

extern main
global entry
entry:
    ; setting up segment ans stack registers
    xor ax, ax
    mov es, ax
    mov ds, ax
    mov ss, ax
    mov esp, stack_top

    call EnableA20

    ; get VESA informaion
    mov di, 0
    mov es, di
    mov di, vbe_struct
    mov ax, 0x4F00
    int 0x10
    cmp ax, 0x004F
    je .continue
    mov si, vesa_error
    call puts
    hlt

.continue:
    ; now time to load the GDT
    lgdt [GDT_desc]

    ; set the controll flag as 1
    mov eax, cr0
    or al, 1
    mov cr0, eax

    jmp 08h:Pmode

[bits 32]
Pmode:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov fs, ax
    mov gs, ax

    and edx, 0xFF
    ;mov edx, 0x100
    push vbe_struct
    push edx
    call main

.halt:
    jmp .halt

vbe_struct:
    .signature:         db 'VBE2'
    .info_table:        resb 512 - 4

vesa_error:             db 'Error VESA', 0
msg:                    db 'hello' ,0

GDT:
    ; reservered
    dq 0

    ; Code segment 32 bit
    dw 0FFFFh
    dw 0
    db 0
    db 10011010b
    db 11001111b
    db 0

    ; Data segment 32 bit
    dw 0FFFFh
    dw 0
    db 0
    db 10010010b
    db 11001111b
    db 0

    ; 16-bit code segment
    dw 0FFFFh
    dw 0
    db 0
    db 10011010b
    db 00001111b
    db 0

    ; 16-bit data segment
    dw 0FFFFh
    dw 0
    db 0
    db 10010010b
    db 00001111b
    db 0

GDT_desc:
    dw GDT_desc - GDT - 1
    dd GDT

; puts function
puts:
	pusha
    mov ah, 0Eh
	jmp .loop

.loop:
	lodsb
	cmp al, 0
	je .done
    int 10h
	jmp .loop

.done:
	popa
    ret

; A20 Gate enable
EnableA20:
	pusha
    ; First, check if A20 is already enabled
    in al, 0x92
    test al, 2
    jnz A20AlreadyEnabled

    ; A20 is not enabled, so enable it
    cli

    ; Send the unlock sequence to the keyboard controller
    mov al, 0xd1
    out 0x64, al
    in al, 0x60
    test al, 2
    jnz $

    mov al, 0xdf
    out 0x60, al
    in al, 0x60
    test al, 2
    jnz $

    ; A20 is now enabled
	popa
    sti
    ret

A20AlreadyEnabled:
	popa
    ret

section .bss
stack_bottom:
    resb 0x1000
stack_top:
