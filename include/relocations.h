#pragma once

#include "parser_elf.h"
#include <sys/mman.h>

/// @brief Apply relocations for a loaded ELF file
/// @param base_addr Base address where the ELF is loaded
/// @param load_segments Array of loadable segments
/// @param load_count Number of loadable segments
/// @param library Opened ELF file
/// @param ehdr ELF header pointer
/// @return 1 on success, 0 on failure
int relocations(void *base_addr, Elf64_Phdr *load_segments, int load_count,
                      FILE *library, Elf64_Ehdr *ehdr);