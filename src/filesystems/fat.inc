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
    bpb.jump                rb 3
    bpb.oem_id              rb 8
    bpb.bytes_per_sector    rw 1
    bpb.sectors_per_cluster rb 1
    bpb.reserved_sectors    rw 1
    bpb.num_fats            rb 1
    bpb.root_dir_entries    rw 1
    bpb.total_sectors16     rw 1
    bpb.media_descriptor    rb 1
    bpb.sectors_per_fat     rw 1
    bpb.sectors_per_track   rw 1
    bpb.number_of_heads     rw 1
    bpb.hidden_sectors      rd 1
    bpb.total_sectors32     rd 1
    bpb.sizeof              = $
end virtual

virtual at 0 
    fp.first_sector        rd 1
    fp.total_sectors       rd 1
    fp.sectors_per_fat     rw 1
    fp.sectors_per_cluster rw 1
    fp.root_dir_sectors    rw 1
    fp.first_data_sector   rd 1 ; Relativo ao first_sector
    fp.first_fat_sector    rd 1 ; Relativo ao first_sector
    fp.data_sectors        rd 1
    fp.total_clusters      rw 1
    fp.sizeof              = $
end virtual

; Calcula o primeiro setor de um cluster
; Entrada:
;   AX: Cluster
;   DS:DI: Endereço da estrutura de partição
; Saída:
;   DX:AX: Setor
fat_get_cluster_sector:
	; first_cluster_sector = ((cluster - 2) * sectors_per_cluster) + first_data_sector
	sub ax, 2
	; ax = cluster - 2
	mov dx, word[di+fp.sectors_per_cluster]
	mul dx
	; DX:AX = (cluster - 2) * sectors_per_cluster
	add ax, word[di+fp.first_data_sector]
	adc dx, word[di+fp.first_data_sector+2]
	ret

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
	mov word[di+fp.first_sector], ax
	mov word[di+fp.first_sector+2], dx
	
	; Barrar bytes_per_sector != 512
	cmp word[es:bx+bpb.bytes_per_sector], 512
	jne .invalid_sector_size
	
	; Sectors per cluster
	mov ax, word[es:bx+bpb.sectors_per_cluster]
	mov word[di+fp.sectors_per_cluster], ax
	
	; Total sectors
	mov ax, word[es:bx+bpb.total_sectors16]
	test ax, ax
	jnz .total_sectors16
	mov ax, word[es:bx+bpb.total_sectors32]
	mov dx, word[es:bx+bpb.total_sectors32+2]
	jmp .total_sectors_ok
.total_sectors16:
	mov dx, 0
.total_sectors_ok:	
	mov word[di+fp.total_sectors], ax
	mov word[di+fp.total_sectors+2], dx
	or ax, dx 
	jz .invalid_bpb
   
	; Fat size
	mov ax, word[es:bx+bpb.sectors_per_fat]
	mov word[di+fp.sectors_per_fat], ax
	test ax, ax
	jz .fat32
	
	; root_dir_sectors = ((root_dir_entries * 32) + 511) / 512
	push bx
	mov ax, word[es:bx+bpb.root_dir_entries]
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
	mov word[di+fp.root_dir_sectors], ax
	
	; first_data_sector = reserved_sectors + root_dir_sectors + (num_fats * sectors_per_fat)
	mov al, byte[es:bx+bpb.num_fats]
	mov ah, 0
	mov dx, word[di+fp.sectors_per_fat]
	mul dx
	; DX:AX = num_fats * sectors_per_fat
	add ax, word[di+fp.root_dir_sectors]
	adc dx, 0
	; DX:AX = root_dir_sectors + (num_fats * sectors_per_fat)
	add ax, word[es:bx+bpb.reserved_sectors]
	adc dx, 0
	; DX:AX = first_data_sector
	mov word[di+fp.first_data_sector], ax
	mov word[di+fp.first_data_sector+2], dx
	
	; first_fat_sector = reserved_sectors
	mov ax, word[es:bx+bpb.reserved_sectors]
	mov word[di+fp.first_fat_sector], ax
	mov word[di+fp.first_fat_sector+2], 0
	
	; data_sectors = total_sectors - first_data_sector
	push bx
	mov ax, word[di+fp.total_sectors]
	mov dx, word[di+fp.total_sectors+2]
	; DX:AX = total_sectors
	mov bx, word[di+fp.first_data_sector]
	mov cx, word[di+fp.first_data_sector+2]
	; CX:BX = first_data_sector
	sub ax, bx
	sbb dx, cx
	; DX:AX = data_sectors
	mov word[di+fp.data_sectors], ax
	mov word[di+fp.data_sectors+2], dx
	pop bx
	
	; total_clusters = data_sectors / sectors_per_cluster;
	mov cx, word[di+fp.sectors_per_cluster]
	div cx
	; AX = total_clusters
	mov word[di+fp.total_clusters], ax
	; < 4085: FAT12
	; >= 4085 && < 65525: FAT16
	; >= 65525: FAT32
	cmp ax, 4085
	jb .fat12
	jae .fat16
	jmp .fat32
.failed_to_read_disk:
	print failed_to_read_msg
	putc ' '
	print disk_msg
	newline
	jmp .error
.invalid_sector_size:
	print fat_invalid_sector_size_err_msg
	newline
	jmp .error
.invalid_bpb:
	print fat_invalid_bpb_err_msg
	newline
	jmp .error
.error:
	stc
	jmp .ret
.fat12:
	print fat_common_msg
	putc ' '
	print fat_name_fat12
	putc ' '
	print fat_identified_msg
	newline
	jmp .success
.fat16:
	print fat_common_msg
	putc ' '
	print fat_name_fat16
	putc ' '
	print fat_identified_msg
	newline
	jmp .success
.fat32:
	print fat_common_msg
	putc ' '
	print fat_name_fat32
	putc ' '
	print fat_identified_msg
	newline
	print fat_name_fat32
	putc ' '
	print not_supported_msg
	newline
	jmp .error
.success:
	clc
.ret:
	pop dx
	pop cx
	pop bx
	pop ax
	ret

fat_name_fat12:                  db 'FAT12', 0
fat_name_fat16:                  db 'FAT16', 0
fat_name_fat32:                  db 'FAT32', 0
fat_common_msg:                  db 'FAT:', 0
fat_invalid_sector_size_err_msg: db 'Tamanho do setor invalido', 0
fat_identified_msg:              db 'identificado', 0
fat_invalid_bpb_err_msg:         db 'BPB invalida', 0

fat_bytes_per_sector_msg:        db 'bytes_per_sector', 0
fat_sectors_per_cluster_msg:     db 'sectors_per_cluster', 0
fat_reserved_sectors_msg:        db 'reserved_sectors', 0
fat_num_fats_msg:                db 'num_fats', 0
fat_root_dir_entries_msg:        db 'root_dir_entries', 0
fat_total_sectors16_msg:         db 'total_sectors16', 0
fat_media_descriptor_msg:        db 'media_descriptor', 0
fat_sectors_per_fat_msg:         db 'sectors_per_fat', 0
fat_sectors_per_track_msg:       db 'sectors_per_track', 0
fat_number_of_heads_msg:         db 'number_of_heads', 0
fat_hidden_sectors_msg:          db 'hidden_sectors', 0
fat_total_sectors32_msg:         db 'total_sectors32', 0
