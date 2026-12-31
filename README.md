# Sedloader

Bootloader do sedge feito totalmente em assembly!

Isso é uma reescrita do OS, só que agora separado do repositório(foi privado).
Tô de férias, ent o desenvolvimento vai ser bem rápido, além de não ser meu primeiro bootloader.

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

Para instalar o bootloader em um disco/imagem, você precisa de, no mínimo 32 setores reservados num disco floppy(Formatado com FAT):
```bash
./install <disco>
```

## Licença
Sedloader usa a licença [MIT](LICENSE)
