#pragma once

#include <err.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define EI_NIDENT 16
#define ELFMAG0 0x7f
#define ELFMAG1 'E'
#define ELFMAG2 'L'
#define ELFMAG3 'F'
#define ELFCLASS64 2
#define ET_DYN 3
#define ET_x64 62

#define PT_LOAD 1
#define PT_DYNAMIC 2

#define DT_NULL 0
#define DT_RELA 7
#define DT_RELASZ 8
#define DT_RELAENT 9

#define R_X86_64_RELATIVE 8
#define R_AARCH64_RELATIVE 1027

#define PF_X (1 << 0)        
#define PF_W (1 << 1)
#define PF_R (1 << 2)

/// @brief ELF file header structure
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

/// @brief ELF program header
typedef struct {
  uint32_t p_type;
  uint32_t p_flags;
  uint64_t p_offset;
  uint64_t p_vaddr;
  uint64_t p_paddr;
  uint64_t p_filesz;
  uint64_t p_memsz;
  uint64_t p_align;
} Elf64_Phdr;

/// @brief ELF dynamic section entry
typedef struct
{
  uint64_t d_tag;
  union
    {
      uint64_t d_val;
      uint64_t d_ptr;
    } d_un;
} Elf64_Dyn;

/// @brief ELF relocation entry with addend
typedef struct {
  uint64_t r_offset;
  uint64_t r_info;
  int64_t r_addend;
} Elf64_Rela;

/// @brief Parse ELF header from file
/// @param library Opened ELF file
/// @param ehdr_ptr Pointer to ELF header struct
void parse_elf(FILE *library, Elf64_Ehdr *ehdr_ptr);

/// @brief Check if ELF file is valid
/// @param library Opened ELF file
/// @param ehdr_ptr Pointer to ELF header struct
/// @return 1 if valid, 0 otherwise
int is_valid_elf(FILE *library, Elf64_Ehdr *ehdr_ptr);

/// @brief Compute total memory size for loadable segments
/// @param load_segments Array of program headers
/// @param count Number of segments
/// @return Total memory size needed
uint64_t total_mem_load_size(Elf64_Phdr *load_segments, int count);

/// @brief Parse and verify program headers, fill load_segments
/// @param library Opened ELF file
/// @param ehdr_ptr Pointer to ELF header struct
/// @param load_segments Array to fill with loadable segments
/// @return Number of loadable segments, 0 on error
int parse_and_verify_program_headers(FILE *library, Elf64_Ehdr *ehdr_ptr,
                                     Elf64_Phdr *load_segments);