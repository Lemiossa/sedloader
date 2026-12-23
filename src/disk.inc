; disk.inc
; Criado por Matheus Leme da Silva
%ifndef DISK_INC
%define DISK_INC
bits 16
cpu 8086

struc disk_address_packet
	.size: resb 1
	.res: resb 1
	.sectors: resw 1
	.offset: resw 1
	.segment: resw 1
	.lba: resd 1
endstruc

; Verifica se um drive tem suporte a EDD ou não
;     DL: Drive
disk_check_edd:
	push ax
	push bx
	push cx
	push dx
	mov ah, 0x41
	mov bx, 0x55AA
	int 0x13
	jc .error
	cmp bx, 0xAA55
	jne .error
	test cx, 1 ; bit 0 significa suporte as funcs extendidas
	jz .error
	jmp .success
.error:
	stc
	jmp .ret
.success:
	clc
.ret:
	pop dx
	pop cx
	pop bx
	pop ax
	ret

; Lê um disco
;     DS:SI DAP
;     DL: Drive
disk_read:
	push ax
	push cx
	call disk_check_edd
	jc .error
	mov cx, 3
.read_loop:
	push dx
	mov ah, 0x42
	int 0x13
	pop dx
	jnc .success
	push dx
	mov ah, 0x00
	int 0x13
	pop dx
	jc .error
	loop .read_loop
.error:
	stc
	jmp .ret
.success:
	clc
.ret:
	pop cx
	pop ax
	ret

%endif ; DISK_INC