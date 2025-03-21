#pragma once

#include <dlfcn.h>
#include "parser_elf.h"

void *my_dlopen(char *filename);

void *my_dlsym(void *handle, char *function_name);

