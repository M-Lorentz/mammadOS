%include "macros.inc"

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

