# Makefile
# Criado por Matheus Leme da Silva

-include config.mk 

VERSION := v0.1.0
NAME := sedloader

BUILD_DIR := $(CURDIR)/build 
BIN_DIR := $(BUILD_DIR)/bin

AS ?= nasm

ASFLAGS := -DVERSION=\"$(VERSION)\"
