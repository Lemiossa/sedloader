/*
install.c
Instalador do bootloader
Copyright 2026 Matheus Leme da Silva
Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the “Software”),
to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense,
and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
DEALINGS IN THE SOFTWARE.
*/
#include "stage1.h"
#include "stage2.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <errno.h>

#define SECTOR_SIZE 512

typedef struct {
    uint8_t jump[3];
    uint8_t res0[59];
    uint8_t code[384];
    uint8_t res1[64];
    uint16_t boot_signature;
} __attribute__((packed)) boot_sector_t;


/* Retorna o tamanho de um arquivo em f */
uint32_t get_file_len(FILE *f) {
    if (!f) return 0;
    long old_offset = ftell(f);
    if (old_offset == -1) return 0;
    if (fseek(f, 0, SEEK_END) != 0) return 0;
    long size = ftell(f);
    fseek(f, old_offset, SEEK_SET);
    return (uint32_t)size;
}

/* Lê um setor de um arquivo */
/* Retorna 0 se sucesso */
int read_sector(FILE *f, uint32_t lba, void *out) {
    if (!f || !out) return 1;
    uint32_t offset = lba * SECTOR_SIZE;
    long old_offset = ftell(f);
    if (old_offset == -1) return 1;
    if (fseek(f, offset, SEEK_SET) == -1) return 1;
    unsigned long bytes = fread(out, 1, SECTOR_SIZE, f);
    fseek(f, old_offset, SEEK_SET);
    return bytes != SECTOR_SIZE;
}

/* Escreve um setor de um arquivo */
/* Retorna 0 se sucesso */
int write_sector(FILE *f, uint32_t lba, void *src) {
    if (!f || !src) return 1;
    uint32_t offset = lba * SECTOR_SIZE;
    long old_offset = ftell(f);
    if (old_offset == -1) return 1;
    if (fseek(f, offset, SEEK_SET) == -1) return 1;
    unsigned long bytes = fwrite(src, 1, SECTOR_SIZE, f);
    fseek(f, old_offset, SEEK_SET);
    return bytes != SECTOR_SIZE;
}

int main(int argc, char **argv) {
    printf("Sedloader %s\r\n", VERSION);
    if (argc < 2) {
        fprintf(stderr, "Usage: %s image\r\n", argv[0]);
        return 1;
    }
    
    if (argc > 2)
        fprintf(stderr, "Warning: more than one argument passed, the rest will be ignored.\r\n");
    
    FILE *f = fopen(argv[1], "r+b");
    if (!f) {
        fprintf(stderr, "Failed to open file: %s. Error: %s\r\n", argv[1], strerror(errno));
        return 1;
    }
    
    uint32_t bootloader_len = stage1_len + stage2_len;
    uint32_t file_len = get_file_len(f);
    
    if (file_len < bootloader_len) {
        fprintf(stderr, "File smaller than bootloader.\r\n");
        fclose(f);
        return 1;
    }
    
    uint8_t tmp_sector[SECTOR_SIZE];
    if (read_sector(f, 0, tmp_sector)) {
        fprintf(stderr, "Failed to read boot sector.\r\n");
        fclose(f);
        return 1;   
    }
    
    boot_sector_t *b = (boot_sector_t *)tmp_sector;
    memcpy(b->jump, ((boot_sector_t *)&stage1[0])->jump, sizeof(b->jump));
    memcpy(b->code, ((boot_sector_t *)&stage1[0])->code, sizeof(b->code));
    b->boot_signature = 0xAA55;
    if (write_sector(f, 0, b)) {
        fprintf(stderr, "Failed to write boot sector.\r\n");
        fclose(f);
        return 1;   
    }
    
    uint32_t stage2_sectors = stage2_len / SECTOR_SIZE;
    for (uint32_t i = 0; i < stage2_sectors; i++) {
        uint8_t *s = stage2 + (i * 512);
        if(write_sector(f, i + 1, s)) {
            fprintf(stderr, "Failed to write sector %u.\r\n", i+1);
            fclose(f);
        }
    }
    
    fclose(f);
    return 0;
}
