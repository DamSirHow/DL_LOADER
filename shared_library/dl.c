#include "dl.h"
void *my_dlopen(char *filename) { return dlopen(filename, RTLD_LAZY); }

void *my_dlsym(void *handle, char *function_name) {
  return dlsym(handle, function_name);
}
