section .text

global load_mpl4t_addr
load_mpl4t_addr:
    push ebp
    mov ebp, esp

    mov edi, [ebp + 8]
    mov cr3, edi

    mov esp, ebp
    pop ebp

    ret

CR4_PAE_ENABLE equ 1 << 5

global enable_PAE
enable_PAE:
   mov eax, cr4
   or eax, CR4_PAE_ENABLE
   mov cr4, eax

   ret

EFER_MSR equ 0xC0000080
EFER_LM_ENABLE equ 1 << 8

global set_LME
set_LME:
    mov ecx, EFER_MSR
    rdmsr
    or eax, EFER_LM_ENABLE
    wrmsr
    ret
