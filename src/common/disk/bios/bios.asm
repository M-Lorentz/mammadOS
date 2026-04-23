%include "macros.inc"


;   @param 1: drive_num                         ;
;   @param 2: address to load the file		    ;
;global get_disk_info
;get_disk_info:
;    [bits 32]
;    push ebp
;    mov ebp ,esp
;
;    push ebx
;    push es
;
;    RMode
;    xor eax, eax
;
;    mov dl, [ebp + 8]
;    LinearToSegOffset [ebp + 12], es, ebx, bx
;    mov ah, 0x25
;
;	int 13h
;	jc .fucked_up
;
;    mov cx, 1
;    jmp .return
;
;.fucked_up:
;    mov cx, 0
;
;.return:
;    PMode
;    mov ax, cx
;
;	pop es
;    pop ebx
;
;    mov esp, ebp
;    pop ebp
;	ret





;   @param 1: drive_num                         ;
;   @param 2: LBA value to load into mem		;
;   @param 3: address to load the file		    ;
;   @param 4: sector count to read			    ;
;   @param 5: spt                               ;
;   @param 6: hpc                               ;
;												;	
;	@return 1 success 0 failure					;
global bios_disk_read
bios_disk_read:
    [bits 32]
    push ebp
    mov ebp, esp

    push ebx
    push es

    RMode
    xor eax, eax
    
    mov ax, [ebp + 12]  ; lba to chs
	call lba2chs
    mov ax, [ebp + 20]  ; sector count

	mov dl, [ebp +8]    ; drive_num
	mov ah, 02h

    LinearToSegOffset [ebp + 16], es, ebx, bx

	int 13h
	jc .fucked_up

    mov cx, 1
    jmp .return

.fucked_up:
    mov cx, 0

.return:
    PMode
    mov ax, cx

	pop es
    pop ebx

    mov esp, ebp
    pop ebp
	ret


[bits 16]
lba2chs:
	xor dx, dx
	div word [ebp + 24]
	inc dl
	mov cl, dl		; sector number

	xor dx, dx
	div word [ebp + 28]
	mov dh, dl
	mov ch, al
	ret


; param: drive_num
global get_drive_param
get_drive_param:
	; respect to registers
	[bits 32]
    push ebp
    mov ebp, esp

    push ebx
    push esi
    push edi
    push es

    xor eax, eax

    RMode

	mov dl, [ebp + 8]
	xor di, di
	mov es, di
	mov ah, 08h

	int 13h
	jc .fucked_up

	mov bl, ch
	mov bh, cl
	shr bh, 6
	inc bx
    mov di, [ebp + 12]
	mov [di], bx		; total cylinders

	mov bl, cl
	and bl, 0x3F
    mov di, [ebp + 16]
	mov [di], bl				; sector per track

	inc dh
    mov di, [ebp + 20]
	mov [di], dh				; heads per cylinder
    
    PMode
    mov cx, 1
    jmp .return

.fucked_up:
	mov cx, 0

.return:
    mov ax, cx
	pop es
    pop edi
    pop esi
    pop ebx

    mov esp, ebp
    pop ebp
	ret

