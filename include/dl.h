#pragma once

#include <dlfcn.h>
#include "load_segments_memory.h"
#include "relocations.h"

void *my_dlopen(char *filename);

void *my_dlsym(void *handle, char *function_name);

