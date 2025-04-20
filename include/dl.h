#pragma once

#include <dlfcn.h>
#include "load_segments_memory.h"
#include "relocations.h"
#include <string.h>

typedef struct {
    const char *name;
    void *address;
  } dyn_sym;
  
  typedef struct {
    int size;
    dyn_sym *symbols;
  } dyn_sym_tab;

void *my_dlopen(char *filename);

void *my_dlsym(void *handle, char *function_name);

