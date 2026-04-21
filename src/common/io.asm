global x86_outb
x86_outb:
    [bits 32]
    push ebp
    mov ebp, esp

    mov dx, [ebp + 8]
    mov al, [ebp + 12]
    out dx, al

    mov esp, ebp
    pop ebp
    ret

global x86_outl
x86_outl:
    [bits 32]
    push ebp
    mov ebp, esp

    mov dx, [ebp + 8]
    mov eax, [ebp + 12]
    out dx, eax

    mov esp, ebp
    pop ebp
    ret

global x86_inb
x86_inb:
    [bits 32]
    push ebp
    mov ebp, esp

    mov dx, [ebp + 8]
    in al, dx

    mov esp, ebp
    pop ebp

    ret

global x86_inw
x86_inw:
    [bits 32]
    push ebp
    mov ebp, esp

    mov dx, [ebp + 8]
    in ax, dx

    mov esp, ebp
    pop ebp

    ret

global x86_inl
x86_inl:
    [bits 32]
    push ebp
    mov ebp, esp

    mov dx, [ebp + 8]
    in eax, dx

    mov esp, ebp
    pop ebp
    ret

global x86_insw
x86_insw:
    push ebp
    mov ebp, esp

    push edi
    push ecx
    push edx

    mov edi, [ebp + 8]
    mov ecx, [ebp + 12]
    mov edx, [ebp + 16]
    rep insw

    pop edx
    pop ecx
    pop edi

    mov esp, ebp
    pop ebp

    ret

%macro LinearToSegOffset 4

    mov %3, %1      ; linear address to eax
    shr %3, 4
    mov %2, %4
    mov %3, %1      ; linear address to eax
    and %3, 0xf

%endmacro

%macro RMode 0

    [bits 32]
    cli
    jmp dword 18h:.pmode16         ; 1 - jump to 16-bit protected mode segment

.pmode16:
    [bits 16]
    ; 2 - disable protected mode bit in cr0
    mov eax, cr0
    and eax, ~1
    mov cr0, eax

    ; 3 - jump to real mode
    jmp dword 00h:.rmode

.rmode:
    ; 4 - setup segments
    mov ax, 0
    mov ds, ax
    mov ss, ax
    mov es, ax

    ; 5 - enable interrupts
    sti

%endmacro

%macro PMode 0
    cli

    ; 4 - set protection enable flag in CR0
    mov eax, cr0
    or eax, 1
    mov cr0, eax

    ; 5 - far jump into protected mode
    jmp dword 08h:.pmode

.pmode:
    ; we are now in protected mode!
    [bits 32]
    
    ; 6 - setup segment registers
    mov ax, 0x10
    mov ds, ax
    mov ss, ax

%endmacro

;
; int Memdetect(Mem_Map* map, uint32_t* contID);
;
global MemDetect
MemDetect:
    [bits 32]
    push ebp
    mov ebp, esp

    push edx
    push ecx
    push ebx
    push di
    push si

    RMode

    mov edx, 0x534D4150             ; "SMAP" - signature
    xor ebx, ebx                    ; clear ebx
    LinearToSegOffset [ebp + 8], es, edi, di
    LinearToSegOffset [ebp + 12], ds, esi, si
    mov ebx, ds:[si]
    ; mov [es:di + 20], dword 0
    mov eax, 0xE820                 ; set interrupt (ax=E820h)
    mov ecx, 24                     ; reading 24 bytes
    int 15h                         ; obvious as I said
    jc .error                       ; function is not supported
    mov edx, 0x534D4150             ; edx is fucked up and has to be set again
    cmp edx, eax                    ; if eax isn't equal to edx then 
    jne .error                      ; it means it is fucked up somehow

    mov ds:[si], ebx

    jmp .done


.error:
    mov ecx, -1

.done:
    PMode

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

global panic
panic:
    cli
    hlt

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
