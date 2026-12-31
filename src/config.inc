; config.inc
; Configurações estáticas do bootloader
; Copyright 2026 Matheus Leme da Silva
; Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the “Software”),
; to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense,
; and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
; The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
; THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
; FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
; LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
; DEALINGS IN THE SOFTWARE.

DEBUG                 equ 0

STAGE1_SEG            equ 0x0000
STAGE1_OFF            equ 0x7C00

STAGE2_SEG            equ 0x0000
STAGE2_OFF            equ 0x8000
STAGE2_SCT            equ 16
STAGE2_LBA            equ 1
SECTOR_SIZE           equ 512

TMP_SECTOR_BUFFER_SEG equ 0x0000
TMP_SECTOR_BUFFER_OFF equ 0x0500
