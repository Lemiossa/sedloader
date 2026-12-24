# Makefile
# Criado por Matheus Leme da Silva

-include config.mk 

VERSION 	:= v0.5.0
NAME 		:= sedloader

BUILDDIR 	:= $(CURDIR)/build
SRCDIR     := $(CURDIR)/src

BINDIR 	:= $(BUILDDIR)/bin

AS 			?= nasm
ASFLAGS 	:= -DVERSION=\"$(VERSION)\" -I$(SRCDIR)

STAGE1      := $(BINDIR)/stage1.bin
STAGE2      := $(BINDIR)/stage2.bin

TARGET 		:= $(BINDIR)/$(NAME)

.PHONY: all clean

all: $(TARGET)

clean:
	rm -rf $(BUILD_DIR)

$(TARGET): $(STAGE1) $(STAGE2)
	mkdir -p $(dir $@) 
	cat $^ > $@

$(STAGE1): $(SRCDIR)/stage1.asm
	mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -f bin -o $@ $<

$(STAGE2): $(SRCDIR)/stage2.asm
	mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -f bin -o $@ $<
