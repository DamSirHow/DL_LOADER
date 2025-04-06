#pragma once

#include "parser_elf.h"
#include <stdio.h>
#include <sys/mman.h>
#include <unistd.h>

void *load_segments_memory(Elf64_Phdr *load_segments, int count, FILE *library);