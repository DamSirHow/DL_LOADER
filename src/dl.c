#include "dl.h"
static dyn_sym_tab *global_symbol_table = NULL;

void *my_dlopen(char *filename) {
  FILE *library = fopen(filename, "r");
  if (!library) {
    errx(1, "Error open\n");
  }
  Elf64_Ehdr ehdr;

  if (!is_valid_elf(library, &ehdr)) {
    fclose(library);
    err(1, "Not valid elf\n");
  }
  Elf64_Phdr *load_segments =
      (Elf64_Phdr *)malloc(ehdr.e_phnum * sizeof(Elf64_Phdr));
  if (!load_segments) {
    fclose(library);
    err(1, "Error init ptr load\n");
  }
  if (!parse_and_verify_program_headers(library, &ehdr, load_segments)) {
    free(load_segments);
    fclose(library);
    err(1, "Error parse program header\n");
  }
  /*free(load_segments);
  fclose(library);
  return dlopen(filename, RTLD_LAZY);*/
  void *handle = load_segments_memory(load_segments, ehdr.e_phnum, library);
  if (!handle) {
    free(load_segments);
    fclose(library);
    err(1, "Error loading segments\n");
  }
  if (!relocations(handle, load_segments, ehdr.e_phnum, library, &ehdr)) {
    munmap(handle, total_mem_load_size(load_segments, ehdr.e_phnum));
    free(load_segments);
    fclose(library);
    err(1, "Error relocations\n");
  }
  void *entry_point = (void *)((uint64_t)handle + ehdr.e_entry);
  global_symbol_table = (dyn_sym_tab *)((int *)entry_point);
  printf("Null? %d",global_symbol_table==NULL);
  printf("ici3\n") ;
  for (size_t i = 0; i < global_symbol_table->size; i++) {
    printf("ici4 - %ld\n",i);
    global_symbol_table->symbols[i].address =
        (void *)((uint64_t)handle +
                 (uint64_t)global_symbol_table->symbols[i].address);
  }
  printf("ici2\n") ;
  free(load_segments);
  fclose(library);
  return handle;
}

void *my_dlsym(void *handle, char *function_name) {
  //return dlsym(handle, function_name);
  if (!handle || !function_name || !global_symbol_table) {
      return NULL;
  }
  printf("ici\n") ;
  for (int i = 0; i < global_symbol_table->size; i++) {
      if (strcmp(global_symbol_table->symbols[i].name, function_name) == 0) {
          return global_symbol_table->symbols[i].address;
      }
  }
  
  return NULL;
}
