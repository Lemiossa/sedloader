; console.inc
; Funções comuns de console entre os estágios do bootloader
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

ENDL equ 0x0D, 0x0A, 0x00

; Imprime um caractere
; Entrada:
;   AL: Caractere
; Saída:
;   Nenhuma
print_char:
    push ax
    mov ah, 0x0E
    int 0x10
    pop ax
match =1, SERIAL_QEMU {
    push ax
    push dx
    mov ah, 0x01
    mov dx, 0x00
    int 0x14
    pop dx
    pop ax
}
    ret

; Imprime uma string no console usando print_char
; Entrada:
;   DS:SI: Ponteiro para string
; Saída:
;   Nenhuma
print_string:
    push ax
    push si 
.loop:
    lodsb
    test al, al
    jz .end
    call print_char
    jmp .loop
.end:
    pop si
    pop ax
    ret

