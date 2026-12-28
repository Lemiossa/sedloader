; fat.inc
; Cuida dos sistemas de arquivos FAT
; AVISO: O codigo desse arquivo usa instruções 80386
; LIMITAÇÕES: 
;    - Não suporta filesystems com tamanho de setor diferente de 512 bytes
; Seguindo a documentação: https://wiki.osdev.org/FAT
; Suporta FAT12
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
    bios_parameter_block.jump                rb 3
    bios_parameter_block.oem_id              rb 8
    bios_parameter_block.bytes_per_sector    rw 1
    bios_parameter_block.sectors_per_cluster rb 1
    bios_parameter_block.reserved_sectors    rw 1
    bios_parameter_block.num_fats            rb 1
    bios_parameter_block.root_dir_entries    rw 1
    bios_parameter_block.total_sectors16     rw 1
    bios_parameter_block.media_descriptor    rb 1
    bios_parameter_block.sectors_per_fat     rw 1
    bios_parameter_block.sectors_per_track   rw 1
    bios_parameter_block.number_of_heads     rw 1
    bios_parameter_block.hidden_sectors      rd 1
    bios_parameter_block.total_sectors32     rd 1
    bios_parameter_block.sizeof              = $
end virtual

virtual at 0 
    fat_partition.first_sector      rd 1
    fat_partition.total_sectors     rd 1
    fat_partition.sectors_per_fat   rw 1
    fat_partition.root_dir_sectors  rw 1
    fat_partition.first_data_sector rd 1 ; Relativo ao first_sector
    fat_partition.first_fat_sector  rd 1 ; Relativo ao first_sector
    fat_partition.data_sectors      rd 1
    fat_partition.total_clusters    rw 1
    fat_partition.sizeof            = $
end virtual

; Inicializa FAT
; Entrada:
;   SI: Drive Number do disco
;   DX:AX: Primeiro setor da partição
;   DS:DI: Endereço da estrutura de partição
; Saída:
;   CF: Setado se houver erro
;   DS:DI: Preenchido com os dados da partição
fat_init:
	push ax
	push bx
	push cx
	push dx
	
	; Ler o setor
	mov bx, TMP_SECTOR_BUFFER_SEG
	mov es, bx
	mov bx, TMP_SECTOR_BUFFER_OFF
	mov cx, 1
	call disk_read
	jc .failed_to_read_disk
	; ES:BX = setor na memória
	
	; Salvar first_sector
	mov word[di+fat_partition.first_sector], ax
	mov word[di+fat_partition.first_sector+2], dx
	
	; Barrar bytes_per_sector != 512
	cmp word[es:bx+bios_parameter_block.bytes_per_sector], 512
	jne .invalid_sector_size
	
	; Total sectors
	mov ax, word[es:bx+bios_parameter_block.total_sectors16]
	test ax, ax
	jnz .total_sectors16
	mov ax, word[es:bx+bios_parameter_block.total_sectors32]
	mov dx, word[es:bx+bios_parameter_block.total_sectors32+2]
	jmp .total_sectors_ok
.total_sectors16:
	mov dx, 0
.total_sectors_ok:	
	mov word[di+fat_partition.total_sectors], ax
	mov word[di+fat_partition.total_sectors+2], dx
	or ax, dx 
	jz .invalid_bpb
   
	; Fat size
	mov ax, word[es:bx+bios_parameter_block.sectors_per_fat]
	mov word[di+fat_partition.sectors_per_fat], ax
	test ax, ax
	jz .fat32_not_supported ; sem suporte a FAT32
	
	; root_dir_sectors = ((root_dir_entries * 32) + 511) / 512
	push bx
	mov ax, word[es:bx+bios_parameter_block.root_dir_entries]
	mov bx, 32
	mul bx
	; DX:AX = root_dir_entries * 32
	add ax, 511
	adc dx, 0
	; DX:AX = (root_dir_entries * 32) + 511
	mov bx, 512
	div bx
	pop bx
	
	; AX = root_dir_sectors
	mov word[di+fat_partition.root_dir_sectors], ax
	
	; first_data_sector = reserved_sectors + root_dir_sectors + (num_fats * sectors_per_fat)
	movzx ax, byte[es:bx+bios_parameter_block.num_fats]
	mov dx, word[di+fat_partition.sectors_per_fat]
	mul dx
	; DX:AX = num_fats * sectors_per_fat
	add ax, word[di+fat_partition.root_dir_sectors]
	adc dx, 0
	; DX:AX = root_dir_sectors + (num_fats * sectors_per_fat)
	add ax, word[es:bx+bios_parameter_block.reserved_sectors]
	adc dx, 0
	; DX:AX = first_data_sector
	mov word[di+fat_partition.first_data_sector], ax
	mov word[di+fat_partition.first_data_sector+2], dx
	
	; first_fat_sector = reserved_sectors
	mov ax, word[es:bx+bios_parameter_block.reserved_sectors]
	mov word[di+fat_partition.first_fat_sector], ax
	mov word[di+fat_partition.first_fat_sector], 0
	
	; data_sectors = total_sectors - first_data_sector
	push bx
	mov ax, word[di+fat_partition.total_sectors]
	mov dx, word[di+fat_partition.total_sectors+2]
	; DX:AX = total_sectors
	mov bx, word[di+fat_partition.first_data_sector]
	mov cx, word[di+fat_partition.first_data_sector+2]
	; CX:BX = first_data_sector
	sub ax, bx
	sbb dx, cx
	; DX:AX = data_sectors
	mov word[di+fat_partition.data_sectors], ax
	mov word[di+fat_partition.data_sectors+2], dx
	pop bx
	
	; total_clusters = data_sectors / sectors_per_cluster;
	mov cx, word[es:bx+bios_parameter_block.sectors_per_cluster]
	div cx
	; AX = total_clusters
	mov word[di+fat_partition.total_clusters], ax
	jmp .success
.failed_to_read_disk:
	print fat_failed_to_read_disk_err_msg
	jmp .error
.invalid_sector_size:
	print fat_invalid_sector_size_err_msg
	jmp .error
.fat32_not_supported:
	print fat_fat32_not_supported_err_msg
	jmp .error
.invalid_bpb:
	print fat_invalid_bpb_err_msg
	jmp .error
.error:
	stc
	jmp .ret
.success:
	clc
.ret:
	pop dx
	pop cx
	pop bx
	pop ax
	ret

fat_failed_to_read_disk_err_msg: db 'FAT: Falha ao ler disco.', ENDL
fat_invalid_sector_size_err_msg: db 'FAT: Tamanho do setor invalido', ENDL
fat_invalid_bpb_err_msg:         db 'FAT: BPB invalida', ENDL
fat_fat32_not_supported_err_msg: db 'FAT: FAT32 nao e suportado', ENDL
