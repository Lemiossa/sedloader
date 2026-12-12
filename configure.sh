#!/bin/sh
# Configura o config.mk com cada programa para compilação

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
CONFIG_FILE="$ROOT_DIR/config.mk"

check_cmd() {
	# Procura um comando
	# Retorna 0 se existir
	# $1 = nome do comando
	printf "Checando %s... " "$1"
	if command -v "$1" > /dev/null 2>&1; then
		printf "ok.\r\n"
		return 0
	else
		printf "nao.\r\n"
		return 1
	fi
}


check_and_add_cmd() {
	# Procura um comando e coloca em CONFIG_FILE
	# Retorna 0 se existir
	# $1 = nome do comando
	# $2 = nome da variavel
	printf "Checando %s... " "$1"
	local p="$(command -v "$1")"
	local status="$?"
	if [ "$status" -eq 0 ]; then 
		printf "%s := %s\r\n" "$2" "$p" >> "$CONFIG_FILE"
		printf "ok.\r\n"
		return 0
	else
		printf "nao.\r\n"
		return 1
	fi
}

echo "# Gerado automaticamente por configure.sh" > "$CONFIG_FILE"
echo "# Nao alterar!" >> "$CONFIG_FILE"

check_cmd 			"make" 			|| exit 1
check_and_add_cmd 	"nasm" "AS" 	|| exit 1
