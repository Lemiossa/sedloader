; debug.inc
; Funções para debug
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

; Imprime um Nibble(4-bit)
; Entrada:
;    AL: Nibble
; Saída:
;    Nenhuma
print_nibble:
    push ax
    push bx
    and al, 0x0F
    movzx bx, al
    mov al, byte[cs:.chars+bx]
    call print_char
.ret:
    pop bx
    pop ax
    ret
.chars: db '0123456789abcdef'

; Imprime um byte em al
; Entrada:
;    AL: Byte
; Saída:
;    Nenhuma
print_byte:
    ; Imprimir nibble alto
    push ax
    shr al, 4
    call print_nibble
    pop ax
    ; Imprimir nibble baixo
    push ax
    call print_nibble
    pop ax
    ret

; Imprime um word em ax
; Entrada:
;   AX: Word
; Saída:
;   Nenhuma
print_word:
    push ax
    mov al, ah
    call print_byte
    pop ax
    call print_byte
    ret

; Imprime um dword em ax
; Entrada:
;   DX:AX: Dword
; Saída:
;   Nenhuma
print_dword:
    push ax
    mov ax, dx
    call print_word
    pop ax
    call print_word
    ret

; Imprime N bytes de um buffer
; Entrada:
;   DS:SI: Buffer;
;   CX: N
; Saída:
;   Nenhuma
print_buffer:
    pushs ax, bx
    pushf
    mov bx, 0
    loop .print_loop
    jmp .ret
.print_loop:
    lodsb
    call print_byte
    cmp bx, 20
    jb .no_newline
    mov bx, 0
    newline
.no_newline:
    putc ' '
    inc bx
    loop .print_loop
.ret:
    popf
    pops ax, bx
    ret
