# Sedloader

Bootloader do sedge feito totalmente em assembly!

## Compilando

Execute o script de configuração:
```bash
./configure.sh
```
Ele irá verificar os comandos necessários para compilar e gerar um config.mk
Caso algo não esteja instalado, ele irá avisar.

Após configurar, execute:
```bash
make 
```

## Instalando

Para instalar o bootloader em um disco/imagem, você precisa de, no mínimo 32 setores reservados num disco floppy ou a primeira partição precisa começar no setor 32



## Licença
Sedloader usa a licença [MIT](LICENSE)
