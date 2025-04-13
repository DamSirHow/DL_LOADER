#include "dl.h"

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
  Elf64_Phdr *load_segments = (Elf64_Phdr *)malloc(ehdr.e_phnum * sizeof(Elf64_Phdr));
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

  free(load_segments);
  fclose(library);
  return handle;
}

void *my_dlsym(void *handle, char *function_name) {
  return dlsym(handle, function_name);
}
