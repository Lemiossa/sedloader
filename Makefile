# Makefile
# Criado por Matheus Leme da Silva

-include config.mk 

VERSION     := 0.9.0
NAME        := sedloader

SRCDIR      := $(CURDIR)/src
TESTSDIR    := $(CURDIR)/tests

AS          ?= nasm
CC          ?= gcc
XXD         ?= xxd

MKDIR       := mkdir -p
RM          := rm -f

QEMU        ?= qemu-system-i386
MKFS_FAT    ?= mkfs.fat
MCOPY       ?= mcopy

ASFLAGS     := -dVERSION=\"$(VERSION)\"
CPPFLAGS    := -DVERSION=\"$(VERSION)\"
CFLAGS      := -O2 -Wall -Wextra

STAGE1      := $(CURDIR)/stage1.bin
STAGE2      := $(CURDIR)/stage2.bin

SRC         := $(CURDIR)/install.c
STAGE1_H    := $(CURDIR)/stage1.h
STAGE2_H    := $(CURDIR)/stage2.h

TARGET      ?= $(CURDIR)/$(NAME)-installer

.PHONY: all clean test FORCE

all: $(TARGET) FORCE

clean:
	$(RM) $(STAGE1) $(STAGE2) $(TARGET) $(STAGE1_H) $(STAGE2_H)

test: $(TARGET)
	$(MKDIR) $(TESTSDIR)
	dd if=/dev/zero of=$(TESTSDIR)/disk.img bs=1440k count=1
	$(MKFS_FAT) -F 12 -R 32 -n SEDLOADER $(TESTSDIR)/disk.img
	cp $(TESTSDIR)/disk.img $(TESTSDIR)/disk_copy.img
	$(TARGET) $(TESTSDIR)/disk.img
	$(MKDIR) $(TESTSDIR)/root_dir
	printf "Hello World\r\n" > $(TESTSDIR)/root_dir/text.txt
	$(MCOPY) -i $(TESTSDIR)/disk.img $(TESTSDIR)/root_dir/* "::/"
	$(QEMU) -fda $(TESTSDIR)/disk.img -serial stdio

$(STAGE1_H): $(STAGE1)
	$(MKDIR) $(dir $@)
	$(XXD) -i -n stage1 $< > $@

$(STAGE2_H): $(STAGE2)
	$(MKDIR) $(dir $@)
	$(XXD) -i -n stage2 $< > $@

$(TARGET): $(SRC) $(STAGE1_H) $(STAGE2_H)
	$(MKDIR) $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $<

$(STAGE1): $(SRCDIR)/stage1.asm 
	$(MKDIR) $(dir $@)
	$(AS) $(ASFLAGS) $< $@

$(STAGE2): $(SRCDIR)/stage2.asm
	$(MKDIR) $(dir $@)
	$(AS) $(ASFLAGS) $< $@

# Dependencias manuais aqui
$(SRCDIR)/stage1.asm: $(SRCDIR)/config.inc $(SRCDIR)/macros.inc \
	$(SRCDIR)/io/console.inc $(SRCDIR)/io/disk.inc

$(SRCDIR)/stage2.asm: $(SRCDIR)/config.inc $(SRCDIR)/macros.inc $(SRCDIR)/messages.inc \
	$(SRCDIR)/string.inc \
	$(SRCDIR)/filesystems/fat.inc \
	$(SRCDIR)/io/console.inc $(SRCDIR)/io/disk.inc $(SRCDIR)/io/debug.inc
