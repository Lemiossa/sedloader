; stage2.asm
; Criado por Matheus Leme da Silva

%include "config.inc"

bits 16
cpu 8086
org STAGE2_OFF

_start:
	cli
	mov ax, STAGE2_SEG
	mov es, ax
	mov ds, ax
	mov ss, ax
	mov sp, STAGE1_OFF ; deixar a pilha do stage2 logo abaixo do stage1
	sti
	cld 

	mov si, boot_msg
	call print_string

; Parar a CPU
halt:
	mov si, halt_msg
	call print_string
	cli
	hlt

%include "console.inc"

drive: 								db 0x00
boot_msg: 							db 'Sedloader stage2 ', VERSION, ENDL
disk_err_msg: 						db 'Erro de disco', ENDL
halt_msg:                           db 'Sistema parado', ENDL

times (8 * 1024) - ($ - $$) db 0