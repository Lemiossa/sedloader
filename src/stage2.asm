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
include "config.inc"
include "macros.inc"

use16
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

    mov ax, 0
    mov dx, 0
    mov si, fp
    mov dl, byte[drive]
    call fat_init
    jc .fat_error
    
    mov si, fp
    mov di, .fat_name
    call fat_find_root_dir_entry
    jc .fat_error
    
    putc 'i'
    putc 'n'
    putc 'd'
    putc 'e'
    putc 'x'
    putc '='
    call print_word
    newline
    
    jmp halt
    
.fat_error:
    mov si, fat_err_msg
    call print_string
    jmp halt

.fat_name: db 'TEXT    ', 'TXT'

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

SERIAL_QEMU equ 1

include "io/console.inc"
include "io/disk.inc"
include "io/debug.inc"
include "filesystems/fat.inc"
include "string.inc"
include "messages.inc"

drive:         db 0x00
halt_msg:      db 'System halted', ENDL
init_fat_msg:  db 'Initializing FAT', ENDL
fat_err_msg:   db 'FAT error', ENDL
fp:            times fp_s.sizeof db 0
dap:           times dap_s.sizeof db 0

times (512 - ($ mod 512)) mod 512 db 0 ; multiplo de 512 bytes
