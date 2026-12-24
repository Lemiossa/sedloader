; stage1.asm
; Copyright 2026 Matheus Leme da Silva
; Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the “Software”),
; to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense,
; and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
; The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
; THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
; FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
; LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
; DEALINGS IN THE SOFTWARE.
%include "config.inc"

bits 16
cpu 8086
org STAGE1_OFF

_start:
	cli
	mov ax, STAGE1_SEG
	mov ds, ax
	mov es, ax
	mov ss, ax
	mov sp, STAGE1_OFF ; Pilha cresce pra baixo: fica abaixo do bootloader
	sti 
	cld

	; BIOS coloca o drive(identificador de disco) em dl, salvar ele.
	mov byte[drive], dl

	mov si, boot_msg
	call print_string

	mov bx, STAGE2_SEG
	mov es, bx
	mov bx, STAGE2_OFF

	; ler disco
	mov byte[DAP+disk_address_packet.size], 0x10
	mov byte[DAP+disk_address_packet.res], 0x00
	mov word[DAP+disk_address_packet.sectors], STAGE2_SCT
	mov word[DAP+disk_address_packet.offset], STAGE2_OFF
	mov word[DAP+disk_address_packet.segment], STAGE2_SEG
	mov word[DAP+disk_address_packet.lba], 1
	mov si, DAP
	mov dl, byte[drive]
	call disk_read
	jnc read_ok

	mov si, disk_err_msg
	call print_string
	jmp halt
read_ok:
	mov dl, byte[drive]
	jmp STAGE2_SEG:STAGE2_OFF

; Parar a CPU
halt:
	mov si, halt_msg
	call print_string
	cli
	hlt

%include "disk.inc"
%include "console.inc"

drive: 								db 0x00
boot_msg: 							db 'Sedloader stage1 ', VERSION, ENDL
disk_err_msg: 						db 'Erro de disco', ENDL
halt_msg:                           db 'Sistema parado', ENDL
DAP: times disk_address_packet_size db 0x00

; no byte 446 após o endereço 0x7c00 fica a tabela de partições
; cada uma tem 16 bytes, totalizando 64 bytes até o offset 512 relativo ao 0x7c00
times 446 - ($ - $$) 	db 0
times 64 				db 0

db 0x55
db 0xAA
