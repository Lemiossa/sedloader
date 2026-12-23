# Makefile
# Criado por Matheus Leme da Silva

-include config.mk 

VERSION 	:= v0.4.0
NAME 		:= sedloader

BUILD_DIR 	:= $(CURDIR)/build
SRC_DIR     := $(CURDIR)/src

BIN_DIR 	:= $(BUILD_DIR)/bin

AS 			?= nasm
ASFLAGS 	:= -DVERSION=\"$(VERSION)\" -I$(SRC_DIR)

STAGE1      := $(BIN_DIR)/stage1.bin
STAGE2      := $(BIN_DIR)/stage2.bin

TARGET 		:= $(BIN_DIR)/$(NAME)

.PHONY: all clean

all: $(TARGET)

clean:
	rm -rf $(BUILD_DIR)

$(TARGET): $(STAGE1) $(STAGE2)
	mkdir -p $(dir $@) 
	cat $^ > $@

$(STAGE1): $(SRC_DIR)/stage1.asm
	mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -f bin -o $@ $<

$(STAGE2): $(SRC_DIR)/stage2.asm
	mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -f bin -o $@ $<