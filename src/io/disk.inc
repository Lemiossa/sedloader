; disk.inc
; Funções comuns de disco entre os estágios do bootloader
; Copyright 2026 Matheus Leme da Silva
; Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the “Software”),
; to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense,
; and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
; The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
; THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
; FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
; LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
; DEALINGS IN THE SOFTWARE.
use16

; Lê um disco
; Entrada:
;   ES:BX: Dest
;   DX:AX: Lba
;   CX: Count
;   SI: Drive
; Saída:
;   CF: Setado se houver erro
disk_read:
	push ax
	push bx
	push cx
	push dx
	push si
	push di
	push es
	
	cmp cx, 0
	je .success
	
	push dx
	mov dx, si
	cmp dl, byte[.latest_dl]
	pop dx
	je .read_loop
	
	mov byte[.latest_dl], 0xFF
	
	; Pegar geometria do disco
	push ax
	push bx
	push cx
	push dx
	push es
	
	mov ah, 0x08
	mov di, 0x00
	mov es, di
	mov dx, si
	
	int 0x13
	mov byte[.HDS], dh
	mov byte[.SPT], cl
	
	pop es
	pop dx
	pop cx
	pop bx
	pop ax
	jc .error
	
	inc byte[.HDS]
	jz .error
	and byte[.SPT], 0x3F
	jz .error
	
	push ax
	mov ax, si
	mov byte[.latest_dl], al
	pop ax
.read_loop:
	; Tratar aumento do segmento
	cmp bx, 0x8000
	jb .no_inc_segment
	; if (offset >= 0x8000) { seg += 0x800; off -= 0x8000; }
	sub bx, 0x8000
	push ax
	mov ax, es
	add ax, 0x800
	mov es, ax
	pop ax
.no_inc_segment:
	; converter LBA para CHS
	; dx:ax = LBA
	; Trilha = LBA / SPT
	; Cilindro = Trilha / HDS
	; Cabeça = Trilha % HDS
	; Setor = (LBA % SPT) + 1
	push ax
	push bx
	push cx
	push dx
	
	push bx
	mov bl, byte[.SPT]
	mov bh, 0
	div bx
	; AX = LBA / SPT 
	; DX = LBA % SPT
	inc dx
	and dl, 0x3F
	mov cl, dl
	; CL = Setor
	mov dx, 0
	mov bl, byte[.HDS]
	mov bh, 0
	div bx
	; AX = Cilindro
	; DX = Cabeça
	mov ch, al
	mov dh, dl
	pop bx
	
	; CL = Setor
	; CH = Cilíndro
	; DH = Cabeça
	; ES:BX = Ptr
	
	mov ah, 0x02
	mov al, 1
	mov dl, byte[.latest_dl]
	int 0x13
	
	pop dx
	pop cx
	pop bx
	pop ax
	jc .error
	
	add bx, 512
	
	add ax, 1
	adc dx, 0
	
	loop .read_loop
	jmp .success
.error:
	stc
	jmp .ret
.success:
	clc
.ret:
	pop es
	pop di
	pop si
	pop dx
	pop cx
	pop bx
	pop ax
	ret
.HDS: db 0 
.SPT: db 0
.latest_dl: db 0xFF
