# Estilo de código

## Mensagens e comentários

As mensagens e nomes dos programas devem ser em inglês.
Os comentários e documentação em português.
Usar a linguagem mais simples e as menores mensagens possível, sem firula.

## Assembly
Todo arquivo .asm deve começar com o nome do arquivo uma pequena descrição dele(não é obrigatória) seguido da licença
TEMPLATE:
```asm
; ARQUIVO
; DESCRIÇÃO
; Copyright 2026 Matheus Leme da Silva
; Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the “Software”),
; to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense,
; and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
; The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
; THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
; FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
; LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
; DEALINGS IN THE SOFTWARE.
```

Para operações complexas, SEMPRE escrever passo a passo, por exemplo:
```asm
; Conta = CONTA
...
; DX:AX = Parte
...
; DX:AX = resultado
```

Toda função deve ter um cabeçalho logo acima do rótulo, no seguinte formato:
```asm
; Descrição da função
; Entrada:
;   REG: Descrição do parâmetro
; Saída:
;   REG: Descrição do resultado
nome_da_funcao:
```

- `Entrada:` e `Saída:` são obrigatórios; cada item fica indentado com dois espaços no formato `REG: descrição`
- Quando não houver parâmetros ou resultado, escreva `Nenhuma` como item da seção
- A função não deve sujar nenhum registrador além dos declarados na saída

A Nomeclatura também deve ser em snake_case.

*SEM COMENTÁRIOS OBVIOS NO CÓDIGO*, um exemplo:
```asm
mov ax, 0x10 ; Move 0x10 para ax
```

Toda e qualquer struct deve ter o sufixo _s, por exemplo:
```asm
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
```

## C

Todo arquivo .c deve começar com o nome do arquivo uma pequena descrição dele(não é obrigatória) seguido da licença
TEMPLATE:
```c
/*
ARQUIVO
DESCRIÇÃO
Copyright 2026 Matheus Leme da Silva
Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the “Software”),
to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense,
and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
DEALINGS IN THE SOFTWARE.
*/
```

A Nomeclatura também deve ser em snake_case.

exemplo:
```c
void hello_world(void) {
    printf("Hello World\r\n");
}
```

## Indentação

Use apenas espaços para indentação (4 espaços por nível). Não use tabs.
Exceção: Makefiles.

## Tags

As tags devem ser escritas no formato "MAJOR.MINOR.PATCH".
Ou seja, devem ser 0.6.0, 0.6.1 e etc.
A partir da 0.8.0, o prefixo 'v' é proibido.
