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
include "config.inc"
include "macros.inc"

use16
org STAGE1_OFF
jmp short _start
nop
times 62 - ($ - $$) db 0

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

    ; ler disco
    mov si, dap
    mov byte[si+dap_s.size], 0x10
    mov byte[si+dap_s.res], 0x00
    mov word[si+dap_s.sectors], STAGE2_SCT
    mov word[si+dap_s.offset], STAGE2_OFF
    mov word[si+dap_s.segment], STAGE2_SEG
    mov word[si+dap_s.lba_low], (STAGE2_LBA and 0xFFFF)
    mov word[si+dap_s.lba_low+2], ((STAGE2_LBA shr 16) and 0xFFFF)
    call disk_read
    jnc read_ok

    print disk_err_msg
    jmp halt
read_ok:
    mov dl, byte[drive]
    jmp far STAGE2_SEG:STAGE2_OFF

; Parar a CPU
; Entrada:
;   Nenhuma
; Saída:
;   Nenhuma
halt:
    mov si, halt_msg
    call print_string
    cli
    hlt
    
include "io/disk.inc"
include "io/console.inc"

drive:        db 0x00
disk_err_msg: db 'Disk error', ENDL
halt_msg:     db 'System halted', ENDL
dap:          times dap_s.sizeof db 0

; no byte 446 após o endereço 0x7C00 fica a tabela de partições
; cada uma tem 16 bytes, totalizando 64 bytes até o offset 512 relativo ao 0x7c00
times 446 - ($ - $$)    db 0
times 64                db 0

db 0x55
db 0xAA
