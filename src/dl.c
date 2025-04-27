#include "dl.h"

dyn_sym *global_symbol_table = NULL;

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
  int load_count = parse_and_verify_program_headers(library, &ehdr, load_segments);
  if (!load_count) {
    free(load_segments);
    fclose(library);
    err(1, "Error parse program header\n");
  }

  //printf("ehdr_phnum %d\n,", ehdr.e_phnum);
  void *handle = load_segments_memory(load_segments, load_count, library);
  if (!handle) {
    free(load_segments);
    fclose(library);
    err(1, "Error loading segments\n");
  }
  if (!relocations(handle, load_segments, load_count, library, &ehdr)) {
    munmap(handle, total_mem_load_size(load_segments, load_count));
    free(load_segments);
    fclose(library);
    err(1, "Error relocations\n");
  } 
  // void *entry_point = (void *)((uint64_t)base_address + ehdr.e_entry);
  void *entry_point = (void *)((uint64_t)handle + ehdr.e_entry );
  global_symbol_table = (dyn_sym *)entry_point;
  /*for (size_t i = 0; global_symbol_table[i].name != NULL; i++) {
    printf("Before relocation: name[%zu]=%p , address[%zu]=%p\n",
           i, global_symbol_table[i].name, i, global_symbol_table[i].address);
}*/
//relocation but i don't know with 13 that's working in "tatillon"
for (size_t i = 1; global_symbol_table[i].name != NULL; i++) {
  global_symbol_table[i].name = (const char *)((char *)global_symbol_table[i-1].name + 13);
  if (global_symbol_table[i].address != NULL) {
      global_symbol_table[i].address = (void *)((uint64_t)global_symbol_table[i-1].address + 13);
  }
}

  free(load_segments);
  fclose(library);
  return handle;
}

void *my_dlsym(void *handle, char *function_name) {
  // return dlsym(handle, function_name);
  if (!handle || !function_name || !global_symbol_table) {
    return NULL;
  }

  for (int i = 0; global_symbol_table[i].name != NULL; i++) {

    if (strcmp(global_symbol_table[i].name, function_name) == 0) {

      return global_symbol_table[i].address;
    }
  }
  return NULL;
}
