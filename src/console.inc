%ifndef CONSOLE_INC
%define CONSOLE_INC
bits 16
cpu 8086

%define ENDL `\r\n\0`

; Imprime um caractere
; AL caractere
print_char:
	push ax
	mov ah, 0x0E
	int 0x10
	pop ax
	ret

; Imprime uma string no console usando print_char
; DS:SI Ponteiro para string
print_string:
	push ax
	push si 
.loop:
	lodsb
	test al, al
	jz .end
	call print_char
	jmp .loop
.end:
	pop si 
	pop ax
	ret

%endif ; CONSOLE_INC