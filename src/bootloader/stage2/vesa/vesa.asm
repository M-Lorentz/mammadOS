%include "../../common/macros.inc"

global get_VESA_mode_info
get_VESA_mode_info:
    [bits 32]
    push ebp
    mov ebp, esp

    ; respect OS
    push edx
    push ecx
    push ebx
    push di
    push si

    RMode
    
    mov ax, 0x4F01
    mov cx, [ebp + 8]
    LinearToSegOffset [ebp + 12], es, edi, di
    int 0x10
    cmp ax, 0x004F

    je .success

.error:
    mov cx, 0
    jmp .return

.success:
    mov cx, 1
    
.return:
    PMode
    
    and ecx, 1
    mov eax, ecx

    pop si
    pop di
    pop ebx
    pop ecx
    pop edx

    mov esp, ebp
    pop ebp

    clc
    ret


global set_VESA_mode
set_VESA_mode:
    [bits 32]
    push ebp
    mov ebp, esp

    push edx
    push ecx
    push ebx
    push di
    push si

    RMode

    mov ax, 0x4F02
    mov bx, [ebp + 8]
    int 0x10
    cmp ax, 0x004F

    je .success

.error:
    mov ax, 0
    jmp .return

.success:
    mov ax, 1
    
.return:
    PMode
    
    pop si
    pop di
    pop ebx
    pop ecx
    pop edx

    mov esp, ebp
    pop ebp

    clc
    ret

global edid_check
edid_check:
    [bits 32]
    push ebp
    mov ebp, esp

    push edx
    push ecx
    push ebx
    push di
    push si

    RMode

    xor bx, bx
    xor cx, cx
    mov es, bx
    xor di, di
    mov ax, 0x4F15

    int 0x10
    cmp ax, 0x004F

    je .success

.error:
    mov cx, 0
    jmp .return

.success:
    mov cx, 1
    
.return:
    PMode
    mov ax, cx
    
    pop si
    pop di
    pop ebx
    pop ecx
    pop edx

    mov esp, ebp
    pop ebp

    clc
    ret


global edid_read
edid_read:
    [bits 32]
    push ebp
    mov ebp, esp

    push edx
    push ecx
    push ebx
    push di
    push si

    RMode

    mov bx, 1
    xor dx, dx
    LinearToSegOffset [ebp + 8], es, edi, di
    mov ax, 0x4F15

    int 0x10
    cmp ax, 0x004F

    je .success

.error:
    mov cx, 0
    jmp .return

.success:
    mov cx, 1
    
.return:
    PMode
    mov ax, cx
    
    pop si
    pop di
    pop ebx
    pop ecx
    pop edx

    mov esp, ebp
    pop ebp

    clc
    ret
