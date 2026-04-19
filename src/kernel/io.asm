section .text
global x86_outb
x86_outb:
    [bits 64]
    xor ax, ax
    mov dx, di
    mov ax, si
    out dx, al
    ret


global x86_outl
x86_outl:
    [bits 64]
    mov dx, di
    mov eax, esi
    out dx, eax
    ret

global x86_inb
x86_inb:
    [bits 64]
    xor eax, eax
    mov dx, di
    in al, dx
    ret

global x86_inw
x86_inw:
    [bits 64]
    xor eax, eax
    mov dx, di
    in ax, dx
    ret

global x86_insw
x86_insw:
    [bits 64]
    ; 1st param is in edi
    ; 2nd param is in esi
    ; 3rd param is in edx
    mov ecx, esi
    rep insw
    ret

global x86_inl
x86_inl:
    [bits 64]
    mov dx, di
    in eax, dx
    ret

global panic
panic:
    cli
    hlt
