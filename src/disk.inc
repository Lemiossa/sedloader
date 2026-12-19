; disk.inc
; Criado por Matheus Leme da Silva
bits 16

; Pega o Número de cabeças e o número de setores por trilha 
; Recebe:
;   dl = drive
; Retorna:
;   dh = cabeças
;   cl = setores por trilhas
disk_get_params:
	push ax
	push di 
	push es 
	
	; Para fazer a leitura, a gente precisa das informações do disco: Cabeças, setores e trilhas
	; Usamos bios 13h ah=0x08
	mov ah, 0x08

	; Algumas BIOS tem bugs com ES:DI != 0
	; então, zerar os dois
	xor di, di
	mov es, di
	int 0x13
	jnc .success

	; Retorna o erro
	stc
	jmp .ret
.success:
	; Conseguiu executar
	inc dh ; Cabeças + 1
	and cl, 0x3F ; Setores por trilha
	clc
.ret:
	pop es 
	pop di
	pop ax
	ret