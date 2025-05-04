//Challenge 1
#pragma once

#include "load_segments_memory.h"
#include "relocations.h"
#include <dlfcn.h>
#include <string.h>

/// @brief Structure for dynamic symbol info
typedef struct {
  const char *name;    /* Symbol name */
  void *address;       /* Address of symbol */
} dyn_sym;


/// @brief Loads dynamic library file into memory -- Reimplementation of a partial dlopen
/// @param filename Path to the library file
/// @return Handle to loaded library or NULL if failed
void *my_dlopen(char *filename);

/// @brief Gets symbol address from loaded library -- Reimplementation of a partial dlsym
/// @param handle Handle from my_dlopen
/// @param function_name Name of symbol to find
/// @return Symbol address or NULL if not found
void *my_dlsym(void *handle, char *function_name);
