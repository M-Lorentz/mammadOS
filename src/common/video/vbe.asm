[bits 32]
global fill_screen
fill_screen:
    push ebp
    mov ebp, esp

    push ecx
    push edi

    mov eax, [ebp + 8]
    mov edi, [ebp + 12]
    mov ecx, [ebp + 16]

    cld
    rep stosd

    pop edi
    pop ecx

    mov esp, ebp
    pop ebp

    ret

