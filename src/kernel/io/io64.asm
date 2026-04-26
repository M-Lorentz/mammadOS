section .text
global outb
outb:
    [bits 64]
    xor ax, ax
    mov dx, di
    mov ax, si
    out dx, al
    ret


global outl
outl:
    [bits 64]
    mov dx, di
    mov eax, esi
    out dx, eax
    ret

global inb
inb:
    [bits 64]
    xor eax, eax
    mov dx, di
    in al, dx
    ret

global inw
inw:
    [bits 64]
    xor eax, eax
    mov dx, di
    in ax, dx
    ret

global insw
insw:
    [bits 64]
    ; 1st param is in edi
    ; 2nd param is in esi
    ; 3rd param is in edx
    mov ecx, esi
    rep insw
    ret

global inl
inl:
    [bits 64]
    mov dx, di
    in eax, dx
    ret

global panic
panic:
    [bits 64]
    cli
    hlt
