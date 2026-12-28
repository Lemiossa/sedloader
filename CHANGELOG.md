# Changelog
Todas as versões do sedloader

## [0.6.0] - 27/12/2026

Movi console.inc e disk.inc para src/io/ e renomeei fat.asm para macros.inc.
Adicionei suporte a FAT12 em src/filesystems/fat.inc.
Reescrevi o Makefile: alvo `test` com QEMU, saida dos binarios na raiz e sem pasta build.
O configure.sh agora checa fasm e qemu-system-i386.
stage1 e stage2 usam use16, macros (print) e leitura EDD/LBA; stage2 inicializa o FAT.

## [0.5.0] - 23/12/2026

Mudei o estilo de código.

## [0.4.0] - 22/12/2026

- Stage2 implementado!
- Removi chamadas pra CHS, agora o disk.inc tem funções EDD, mais faceis de usar.

## [0.3.1] - 19/12/2026

Pequena correção no configure.sh:
	*Antes*: deixava passar um comando e tinha duas funções: uma pra checar se um comando existe, e outra que faz isso e ainda adiciona no config.mk
	*Agora*: Fiz a check_cmd fazer os dois e corrigi o problema de deixar um comando inexistente como "ok"
Também criei o arquivo de utilitários de disco no disk.inc em src/

## [0.3.0] - 16/12/2026

- Adicionado primeira interação com o disco: pegar SPT e HDS

## [0.2.0] - 12/12/2026

- Adicionado mensagem de boot que mostra a versão e etc.

## [0.1.0] - 12/12/2026

- Mensagem inicial do bootloader
