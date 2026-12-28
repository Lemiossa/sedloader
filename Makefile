# Makefile
# Criado por Matheus Leme da Silva

-include config.mk 

VERSION 	:= v0.6.0
NAME 		:= sedloader

SRCDIR      := $(CURDIR)/src
TESTSDIR    := $(CURDIR)/tests

AS 			?= nasm
ASFLAGS 	:= -dVERSION=\"$(VERSION)\"

STAGE1      := $(CURDIR)/stage1.bin
STAGE2      := $(CURDIR)/stage2.bin

TARGET 		:= $(CURDIR)/$(NAME)

.PHONY: all clean test

all: $(STAGE1) $(STAGE2)

clean:
	rm -f $(STAGE1) $(STAGE2)

test: $(STAGE1) $(STAGE2)
	mkdir -p $(TESTSDIR)
	cat $(STAGE1) $(STAGE2) > $(TESTSDIR)/sedloader.img
	$(QEMU) -fda $(TESTSDIR)/sedloader.img -serial stdio

$(STAGE1): $(SRCDIR)/stage1.asm
	mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< $@

$(STAGE2): $(SRCDIR)/stage2.asm
	mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< $@
