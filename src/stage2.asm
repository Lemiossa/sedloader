; stage2.asm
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
	mov byte[drive], dl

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
