; string.inc
; Manipulação basica de strings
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

; Verifica se um caractere é maiúsculo
; Entrada:
;   AL: Caractere
; Saída:
;   CF: Setado se é maiúsculo
is_upper:
    cmp al, 'A'
    jb .no
    cmp al, 'Z'
    ja .no
.yes:
    stc
    jmp .ret
.no:
    clc
.ret:
    ret
    
; Verifica se um caractere é minúsculo
; Entrada:
;   AL: Caractere
; Saída:
;   CF: Setado se é minúsculo
is_lower:
    cmp al, 'a'
    jb .no
    cmp al, 'z'
    ja .no
.yes:
    stc
    jmp .ret
.no:
    clc
.ret:
    ret

; Converte um caractere minúsculo pra maiúsculo
; Entrada:
;   AL: Caractere
; Saída:
;   AL: Caractere modificado
to_upper:
    pushf
    call is_lower
    jnc .ret
    ; c = (c - 'a') + 'A'
    ; al = c
    sub al, 'a'
    ; al = c - 'a'
    add al, 'A'
    ; al = (c - 'a') + 'A'
.ret:
    popf
    ret

; Converte um caractere maiúsculo pra minúsculo
; Entrada:
;   AL: Caractere
; Saída:
;   AL: Caractere modificado
to_lower:
    pushf
    call is_upper
    jnc .ret
    ; c = (c - 'A') + 'a'
    ; al = c
    sub al, 'A'
    ; al = c - 'A'
    add al, 'a'
    ; al = (c - 'A') + 'a'
.ret:
    popf
    ret
