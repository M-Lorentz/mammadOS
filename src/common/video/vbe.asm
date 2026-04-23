global fill_screen
fill_screen:
    [bits 32]
    push ebp
    mov ebp, esp

    push ecx
    push edi
    push eax

    mov eax, [ebp + 8]
    mov edi, [ebp + 12]
    mov ecx, [ebp + 16]

    cld
    rep stosd

    pop eax
    pop edi
    pop ecx

    mov esp, ebp
    pop ebp

    ret

global fill_screen64
fill_screen64:
    [bits 64]

    mov rax, rdi
    mov rdi, rsi
    mov rcx, rdx

    cld
    rep stosd

    ret

