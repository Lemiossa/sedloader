; disk.inc
; Funções comuns de disco entre os estágios do bootloader
; Usa interface compatível com DAP, mas não suporta o ultimo campo opcional e nem LBA grande
; Ignora os 2 bits superiores do cilíndro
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

virtual at 0
    dap_s.size     rb 1
    dap_s.res      rb 1
    dap_s.sectors  rw 1
    dap_s.offset   rw 1
    dap_s.segment  rw 1
    dap_s.lba_low  rd 1
    dap_s.lba_high rd 1
    dap_s.sizeof   = $
end virtual

; Lê um disco
; Entrada:
;   DS:SI: Ponteiro pro DAP
;   DL: Drive
; Saída:
;   CF: Setado se houver erro
disk_read:
    pushs ax, bx, cx, dx, si, es
    
    cmp word[si+dap_s.sectors], 0
    je .error
    
    cmp dl, byte[.latest_dl]
    je .start_read
    
    mov byte[.latest_dl], 0xFF
    
    ; Pegar geometria do disco
    pushs ax, bx, cx, dx, di, es
    
    mov ah, 0x08
    mov di, 0x00
    mov es, di
    
    int 0x13
    mov byte[.HDS], dh
    mov byte[.SPT], cl
    
    pops ax, bx, cx, dx, di, es
    jc .error
    
    inc byte[.HDS]
    jz .error
    and byte[.SPT], 0x3F
    jz .error
    
    mov byte[.latest_dl], dl
    
.start_read:
    ; Setar endereço
    mov bx, word[si+dap_s.segment]
    mov es, bx
    mov bx, word[si+dap_s.offset]
    
    mov ax, word[si+dap_s.lba_low]
    mov dx, word[si+dap_s.lba_low+2]
    
    mov cx, word[si+dap_s.sectors]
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
    pushs ax, bx, cx, dx


    ; DX:AX = LBA
    ; Trilha = LBA / SPT
    ; Cilindro = Trilha / HDS
    ; Cabeça = Trilha % HDS
    ; Setor = (LBA % SPT) + 1   
    
    push bx
    mov bl, byte[.SPT]
    mov bh, 0
    div bx
    pop bx
    
    ; AX = LBA / SPT 
    ; DX = LBA % SPT
    inc dx
    and dl, 0x3F
    mov cl, dl
    
    ; CL = Setor
    mov dx, 0
    
    push bx
    mov bl, byte[.HDS]
    mov bh, 0
    div bx
    pop bx
    
    ; AX = Cilindro
    ; DX = Cabeça
    mov ch, al
    mov dh, dl
    
    ; ES:BX = Ptr
    mov ah, 0x02
    mov al, 1
    mov dl, byte[.latest_dl]
    int 0x13
    
    pops ax, bx, cx, dx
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
    pops ax, bx, cx, dx, si, es
    ret
.HDS: db 0 
.SPT: db 0
.latest_dl: db 0xFF
