#pragma once

#include "parser_elf.h"
#include <sys/mman.h>

int relocations(void *base_addr, Elf64_Phdr *load_segments, int load_count,
                      FILE *library, Elf64_Ehdr *ehdr);