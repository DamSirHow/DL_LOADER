#ifndef DL_H
#define DL_H
#include <dlfcn.h>

void *my_dlopen(char *filename);

void *my_dlsym(void *handle, char *function_name);

#endif // define DL_H
