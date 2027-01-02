#!/bin/sh
# Configura o config.mk com cada programa para compilação

ROOT_DIR="$(cd "$(dirname "$0")" && pwd)"
CONFIG_FILE="$ROOT_DIR/config.mk"

check_cmd() {
    # Procura um comando
    # Retorna 0 se existir
    # $1 = nome do comando
    # Define como variável se $2 não estiver vazio(é o nome da variável)
    printf "Checando %s... " "$1"
    if command -v "$1" > /dev/null 2>&1; then
        printf "ok.\r\n"
        if [ -n "$2" ]; then
            printf "%s := %s\r\n" "$2" "$(command -v "$1")" >> "$CONFIG_FILE"
        fi
        return 0
    else
        printf "nao.\r\n"
        return 1
    fi
}

echo "# Gerado automaticamente por configure.sh" > "$CONFIG_FILE"
echo "# Nao alterar!" >> "$CONFIG_FILE"

# Obrigatórios
check_cmd "make"                        || exit 1
check_cmd "fasm"             "AS"       || exit 1
check_cmd "gcc"              "CC"       || exit 1
check_cmd "xxd"              "XXD"      || exit 1

# Opcionais
check_cmd "mkfs.fat"         "MKFS_FAT"
check_cmd "mcopy"            "MCOPY"
check_cmd "qemu-system-i386" "QEMU"
