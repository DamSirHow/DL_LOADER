#pragma once

#include <err.h>
#include <stdint.h>
#include <stdio.h>

#define EI_NIDENT 16
#define ELFMAG0 0x7f
#define ELFMAG1 'E'
#define ELFMAG2 'L'
#define ELFMAG3 'F'
#define ELFCLASS64 2
#define ET_DYN 3
#define ET_x64 62

typedef struct {
  unsigned char e_ident[EI_NIDENT]; // en tete 16 bits
  uint16_t e_type;
  uint16_t e_machine;
  uint32_t e_version;
  uint64_t e_entry;
  uint64_t e_phoff;
  uint64_t e_shoff;
  uint32_t e_flags;
  uint16_t e_ehsize;
  uint16_t e_phentsize;
  uint16_t e_phnum;
  uint16_t e_shentsize;
  uint16_t e_shnum;
  uint16_t e_shstrndx;
} Elf64_Ehdr;

void parse_elf(const char *libpath,Elf64_Ehdr* ehdr_ptr);

int is_valid_elf(const char *libpath);