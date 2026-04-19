section .text

global cpuid_vendor
cpuid_vendor:
    push ebp
    mov ebp, esp

    mov eax, 0
    cpuid

    mov eax, [ebp + 8]
    mov [eax], ebx
    add eax, 4
    mov [eax], edx
    add eax, 4
    mov [eax], ecx

    mov esp, ebp
    pop ebp
    ret

global cpuid_features
cpuid_features:
    push ebp
    mov ebp, esp

    mov eax, 1
    cpuid

    mov eax, [ebp + 8]
    mov [eax], ebx
    add eax, 4
    mov [eax], ecx
    add eax, 4
    mov [eax], edx

    mov esp, ebp
    pop ebp
    ret

global check_long_mode
check_long_mode:
    ; check for extended features of cpu
    mov eax, 0x80000000
    cpuid
    cmp eax, 0x80000001
    jb .no_long_mode

    ; use extended info to test if long mode is available
    mov eax, 0x80000001
    cpuid
    test edx, 1 << 29
    jz .no_long_mode
    mov eax, 1
    ret

.no_long_mode:
    mov eax, 0
    ret
