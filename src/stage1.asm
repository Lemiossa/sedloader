; stage1.asm
; Criado por Matheus Leme da Silva
bits 16
org 0x7c00

cli
xor ax, ax
mov ds, ax
mov es, ax
mov ss, ax
mov sp, 0x7c00 ; Pilha cresce pra baixo: fica abaixo do bootloader
sti 
cld

; BIOS coloca o drive(identificador de disco) em dl, salvar ele.
mov byte[drive], dl

; Para fazer a leitura, a gente precisa das informações do disco: Cabeças, setores e trilhas
; Usamos bios 13h ah=0x08
mov ah, 0x08
; Algumas BIOS tem bugs com ES:DI != 0
; então, zerar os dois
xor di, di
mov es, di
int 0x13
jnc _disk_init_success

; Erro
mov si, disk_err_msg
call print_string
jmp halt
_disk_init_success:
; Conseguiu executar

mov si, boot_msg
call print_string

; Parar a CPU
halt:
	cli
	hlt



; Imprime uma string no console usando put_char
; DS:SI Ponteiro para string
print_string:
	push ax
	push si 
	mov ah, 0x0e
.loop:
	lodsb
	test al, al
	jz .end
	int 0x10
	jmp .loop
.end:
	pop si 
	pop ax
	ret

drive: 			db 0x00
boot_msg: 		db 'Sedloader ', VERSION, `\r\n`, 0x00
disk_err_msg: 	db 'Erro de disco, o sistema nao pode iniciar.', `\r\n`, 0x00

; no byte 446 após o endereço 0x7c00 fica a tabela de partições
; cada uma tem 16 bytes, totalizando 64 bytes até o offset 512 relativo ao 0x7c00
times 446 - ($ - $$) 	db 0
times 64 				db 0

db 0x55
db 0xaa
