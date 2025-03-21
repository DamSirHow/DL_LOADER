#include "dl.h"

void *my_dlopen(char *filename) {
  
  if (is_valid_elf(filename)) {
    return dlopen(filename, RTLD_LAZY);
  }
  err(1, "Not valid elf\n");
}

void *my_dlsym(void *handle, char *function_name) {
  return dlsym(handle, function_name);
}
