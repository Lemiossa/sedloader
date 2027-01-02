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
    bpb_s.jump                rb 3
    bpb_s.oem_id              rb 8
    bpb_s.bytes_per_sector    rw 1
    bpb_s.sectors_per_cluster rb 1
    bpb_s.reserved_sectors    rw 1
    bpb_s.num_fats            rb 1
    bpb_s.root_dir_entries    rw 1
    bpb_s.total_sectors16     rw 1
    bpb_s.media_descriptor    rb 1
    bpb_s.sectors_per_fat     rw 1
    bpb_s.sectors_per_track   rw 1
    bpb_s.number_of_heads     rw 1
    bpb_s.hidden_sectors      rd 1
    bpb_s.total_sectors32     rd 1
    bpb_s.sizeof              = $
end virtual

virtual at 0 
    fp_s.first_sector          rd 1
    fp_s.total_sectors         rd 1
    fp_s.sectors_per_fat       rw 1
    fp_s.sectors_per_cluster   rw 1
    fp_s.root_dir_sectors      rw 1
    fp_s.root_dir_entries      rw 1
    fp_s.first_data_sector     rd 1 ; Relativo ao first_sector
    fp_s.first_fat_sector      rw 1 ; Relativo ao first_sector
    fp_s.first_root_dir_sector rd 1 ; Relativo ao first_sector
    fp_s.data_sectors          rd 1
    fp_s.total_clusters        rw 1
    fp_s.sizeof                = $
end virtual

virtual at 0
    fe_s.name         rb 8
    fe_s.ext          rb 3
    fe_s.attr         rb 1
    fe_s.res0         rb 1
    fe_s.res1         rb 1
    fe_s.ctime        rw 1 ; Hora: 5 bits
                           ; Minutos: 6 bits
                           ; Segundos: 5 bits
    fe_s.cdate        rw 1 ; Ano: 7 bits
                           ; Mês: 4 bits
                           ; Dia: 5 bits
    fe_s.adate        rw 1 ; Igual cdate
    fe_s.cluster_high rw 1
    fe_s.mtime        rw 1 ; Igual ctime
    fe_s.mdate        rw 1 ; igual cdate
    fe_s.cluster_low  rw 1
    fe_s.file_size    rd 1
    fe_s.sizeof       = $
end virtual

; Calcula o primeiro setor de um cluster
; Entrada:
;   AX: Cluster
;   DS:SI: Endereço da estrutura de partição
; Saída:
;   DX:AX: Setor
fat_get_cluster_sector:
    pushf
    ; first_cluster_sector = ((cluster - 2) * sectors_per_cluster) + first_data_sector
    sub ax, 2
    ; ax = cluster - 2
    mov dx, word[si+fp_s.sectors_per_cluster]
    mul dx
    ; DX:AX = (cluster - 2) * sectors_per_cluster
    add ax, word[si+fp_s.first_data_sector]
    adc dx, word[si+fp_s.first_data_sector+2]
    popf
    ret

; Converte nome FAT para normal
; Entrada:
;   DS:SI: Nome FAT
;   ES:DI: Onde vai escrever(deve ter 12 bytes pra caber a string)
; Saída:
;   ES:DI: Preenchido com o nome
fat_name_to_normal_name:
    pushs ax, cx, si, di
    pushf
    cld
    ;  p1       p2
    ; 'XXXXXXXX XXX'
    
    ; copiar p1
    push si
    mov cx, 8
.copy_p1:
    lodsb
    cmp al, ' '
    je .end_copy_p1
    call to_lower
    stosb
    loop .copy_p1
.end_copy_p1:
    pop si
    
    mov al, '.'
    stosb
    
    add si, 8
    
    mov cx, 3
.copy_p2:
    lodsb
    cmp al, ' '
    je .end_copy_p2
    call to_lower
    stosb
    loop .copy_p2
.end_copy_p2:
    
    popf
    pops ax, cx, si, di
    ret

; Converte nome normal para nome FAT
; Entrada:
;   DS:SI: Nome normal
;   ES:DI: Nome FAT(deve ter 11 bytes)
; Saída:
;   ES:DI: Preenchido com o nome
normal_name_to_fat_name:
    pushs ax, cx, si, di
    pushf
    cld
    
    mov cx, 8
.before_dot:
    lodsb
    
    test al, al
    jz .after_dot
    
    cmp al, '.'
    je .after_dot
    
    call to_upper
    stosb
    loop .before_dot
    
    jmp .ret
.after_dot: ; continuar preenchendo com espaços
    test cx, cx
    jz .after_dot_
    
    mov al, ' '
    stosb
    loop .after_dot

.after_dot_:
    mov cx, 3
.after_dot_loop:
    lodsb
    
    test al, al
    jz .after_dot_spaces
    
    call to_upper
    stosb
    loop .after_dot_loop
    
    test cx, cx
    jz .ret
.after_dot_spaces:

    loop .after_dot_loop
    
.ret:
    popf
    pops ax, cx, si, di
    ret

; Inicializa FAT
; Entrada:
;   DL: Drive Number do disco
;   DX:AX: Primeiro setor da partição
;   DS:SI: Endereço da estrutura de partição
; Saída:
;   CF: Setado se houver erro
;   DS:SI: Preenchido com os dados da partição
fat_init:
    pushs ax, bx, cx, dx, es
    
    ; Ler primeiro setor
    push si
    mov si, dap
    mov byte[si+dap_s.size], 0x10
    mov byte[si+dap_s.res], 0x00
    mov word[si+dap_s.sectors], 1
    mov word[si+dap_s.offset], TMP_SECTOR_BUFFER_OFF
    mov word[si+dap_s.segment], TMP_SECTOR_BUFFER_SEG
    mov word[si+dap_s.lba_low], ax
    mov word[si+dap_s.lba_low+2], dx
    call disk_read
    pop si
    jc .failed_to_read_disk

    mov bx, TMP_SECTOR_BUFFER_SEG
    mov es, bx
    mov bx, TMP_SECTOR_BUFFER_OFF
    ; ES:BX = setor na memória
    
    ; Salvar first_sector
    mov word[si+fp_s.first_sector], ax
    mov word[si+fp_s.first_sector+2], dx
    
    ; Barrar bytes_per_sector != SECTOR_SIZE
    cmp word[es:bx+bpb_s.bytes_per_sector], SECTOR_SIZE
    jne .invalid_sector_size
    
    ; Sectors per cluster
    mov ax, word[es:bx+bpb_s.sectors_per_cluster]
    mov word[si+fp_s.sectors_per_cluster], ax

    ; Root dir entries
    mov ax, word[es:bx+bpb_s.root_dir_entries]
    mov word[si+fp_s.root_dir_entries], ax
    
    ; Total sectors
    mov ax, word[es:bx+bpb_s.total_sectors16]
    test ax, ax
    jnz .total_sectors16
    mov ax, word[es:bx+bpb_s.total_sectors32]
    mov dx, word[es:bx+bpb_s.total_sectors32+2]
    jmp .total_sectors_ok
.total_sectors16:
    mov dx, 0
.total_sectors_ok:  
    mov word[si+fp_s.total_sectors], ax
    mov word[si+fp_s.total_sectors+2], dx
    or ax, dx 
    jz .invalid_bpb
   
    ; Fat size
    mov ax, word[es:bx+bpb_s.sectors_per_fat]
    mov word[si+fp_s.sectors_per_fat], ax
    test ax, ax
    jz .fat32
    
    ; root_dir_sectors = ((root_dir_entries * 32) + SECTOR_SIZE - 1) / SECTOR_SIZE
    push bx
    mov ax, word[es:bx+bpb_s.root_dir_entries]
    mov bx, 32
    mul bx
    ; DX:AX = root_dir_entries * 32
    add ax, (SECTOR_SIZE - 1)
    adc dx, 0
    ; DX:AX = (root_dir_entries * 32) + SECTOR_SIZE
    mov bx, SECTOR_SIZE
    div bx
    pop bx
    
    ; AX = root_dir_sectors
    mov word[si+fp_s.root_dir_sectors], ax
    
    ; first_data_sector = reserved_sectors + root_dir_sectors + (num_fats * sectors_per_fat)
    mov al, byte[es:bx+bpb_s.num_fats]
    mov ah, 0
    mov dx, word[si+fp_s.sectors_per_fat]
    mul dx
    ; DX:AX = num_fats * sectors_per_fat
    add ax, word[si+fp_s.root_dir_sectors]
    adc dx, 0
    ; DX:AX = root_dir_sectors + (num_fats * sectors_per_fat)
    add ax, word[es:bx+bpb_s.reserved_sectors]
    adc dx, 0
    ; DX:AX = first_data_sector
    mov word[si+fp_s.first_data_sector], ax
    mov word[si+fp_s.first_data_sector+2], dx
    
    ; first_fat_sector = reserved_sectors
    mov ax, word[es:bx+bpb_s.reserved_sectors]
    mov word[si+fp_s.first_fat_sector], ax
    
    ; data_sectors = total_sectors - first_data_sector
    push bx
    mov ax, word[si+fp_s.total_sectors]
    mov dx, word[si+fp_s.total_sectors+2]
    ; DX:AX = total_sectors
    mov bx, word[si+fp_s.first_data_sector]
    mov cx, word[si+fp_s.first_data_sector+2]
    ; CX:BX = first_data_sector
    sub ax, bx
    sbb dx, cx
    ; DX:AX = data_sectors
    mov word[si+fp_s.data_sectors], ax
    mov word[si+fp_s.data_sectors+2], dx
    pop bx
    
    ; first_root_dir_sector = first_data_sector - root_dir_sectors
    mov ax, word[si+fp_s.first_data_sector]
    mov dx, word[si+fp_s.first_data_sector+2]
    sub ax, word[si+fp_s.root_dir_sectors]
    sbb dx, 0
    ; DX:AX = first_root_dir_sector
    mov word[si+fp_s.first_root_dir_sector], ax
    mov word[si+fp_s.first_root_dir_sector+2], dx
    
    ; total_clusters = data_sectors / sectors_per_cluster;
    mov cx, word[si+fp_s.sectors_per_cluster]
    div cx
    ; AX = total_clusters
    mov word[si+fp_s.total_clusters], ax
    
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
    pops ax, bx, cx, dx, es
    ret

; Retorna uma entrada da root dir
; Entrada:
;   DS:SI: Endereço da estrutura de partição
;   ES:DI: Endereço onde fe_s será preenchido
;   AX: Índice da entrada
; Saída:
;   ES:DI: Preenchido com a entrada
;   CF: Setado se houver erro
fat_get_root_dir_entry:
    pushs ax, bx, cx, dx, si, di, es
    ; entry_offset = index * fe_s.sizeof
    ; sector = first_sector + first_root_dir_sector + (entry_offset / SECTOR_SIZE)
    ; sector_offset = entry_offset % SECTOR_SIZE
    mov bx, fe_s.sizeof
    mul bx
    ; DX:AX = index * fe_s.sizeof
    mov bx, SECTOR_SIZE
    div bx
    ; AX = entry_offset / SECTOR_SIZE
    ; DX = sector_offset
    push dx
    mov dx, 0
    add ax, word[si+fp_s.first_root_dir_sector]
    adc dx, word[si+fp_s.first_root_dir_sector+2]
    ; DX:AX = first_root_dir_sector + (entry_offset / SECTOR_SIZE)
    add ax, word[si+fp_s.first_sector]
    adc dx, word[si+fp_s.first_sector+2]
    ; DX:AX = sector
    
    push si
    mov si, dap
    mov byte[si+dap_s.size], 0x10
    mov byte[si+dap_s.res], 0x00
    mov word[si+dap_s.sectors], 1
    mov word[si+dap_s.offset], TMP_SECTOR_BUFFER_OFF
    mov word[si+dap_s.segment], TMP_SECTOR_BUFFER_SEG
    mov word[si+dap_s.lba_low], ax
    mov word[si+dap_s.lba_low+2], dx
    call disk_read
    pop si
    pop dx
    jc .error
 
    push ds
    mov si, TMP_SECTOR_BUFFER_SEG
    mov ds, si
    mov si, TMP_SECTOR_BUFFER_OFF
    add si, dx
    
    mov cx, fe_s.sizeof
    pushf
    cld
    rep movsb
    popf
    
    pop ds
.success:
    clc
    jmp .ret
.error:
    stc
.ret:
    pops ax, bx, cx, dx, si, di, es
    ret

; Procura uma entrada na root dir pelo nome
; Entrada:
;   DS:SI: Endereço da estrutura de partição
;   ES:DI: Nome FAT
; Saída:
;   CF: Setado se houver erro
;   AX: Índice dentro do root_dir
fat_find_root_dir_entry:
    pushs si, di, es
    mov cx, word[si+fp_s.root_dir_entries]
    mov ax, 0
.find_loop:
    pushs di, es
    push cs
    pop es
    mov di, .fe
    call fat_get_root_dir_entry
    pops di, es
    
    pushs cx, si, di, ds, es
    mov si, .fe
    mov cx, 11
    repe cmpsb
    pops cx, si, di, ds, es
    je .success
    
    inc ax
    loop .find_loop
    jmp .error
.success:
    clc
    jmp .ret
.error:
    stc
.ret:
    pops si, di, es
    ret
.fe: times fe_s.sizeof db 0

fat_name_fat12:                  db 'FAT12', 0
fat_name_fat16:                  db 'FAT16', 0
fat_name_fat32:                  db 'FAT32', 0
fat_common_msg:                  db 'FAT:', 0
fat_invalid_sector_size_err_msg: db 'Invalid sector size', 0
fat_identified_msg:              db 'identified', 0
fat_invalid_bpb_err_msg:         db 'Invalid BPB', 0
