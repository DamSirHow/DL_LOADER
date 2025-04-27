#pragma once

#include "load_segments_memory.h"
#include "relocations.h"
#include <dlfcn.h>
#include <string.h>

typedef struct {
  const char *name;
  void *address;
} dyn_sym;

void *my_dlopen(char *filename);

void *my_dlsym(void *handle, char *function_name);
