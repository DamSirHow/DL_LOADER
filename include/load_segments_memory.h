//Challenge 4
#pragma once

#include "parser_elf.h"
#include <stdio.h>
#include <sys/mman.h>
#include <unistd.h>

/// @brief Load ELF segments into memory with correct permissions
/// @param load_segments ELF program headers
/// @param count Number of segments
/// @param library Opened ELF file
/// @return Base address of mapped memory or NULL on failure
void *load_segments_memory(Elf64_Phdr *load_segments, int count, FILE *library);