#include "parser_elf.h"

static int has_magic_elf_start(Elf64_Ehdr *ehdr_ptr) {
  if (ehdr_ptr->e_ident[0] == ELFMAG0 && ehdr_ptr->e_ident[1] == ELFMAG1 &&
      ehdr_ptr->e_ident[2] == ELFMAG2 && ehdr_ptr->e_ident[3] == ELFMAG3) {
    return 1;
  }
  return 0;
}
static int is_class_64(Elf64_Ehdr *ehdr_ptr) {
  if (ehdr_ptr->e_ident[4] == ELFCLASS64) {
    return 1;
  }
  return 0;
}

static int is_type_dyn(Elf64_Ehdr *ehdr_ptr) {
  if (ehdr_ptr->e_type == ET_DYN)
    ;
  {
    return 1;
  }
  return 0;
}

static int is_architecture_64(Elf64_Ehdr *ehdr_ptr) {
  if (ehdr_ptr->e_machine == ET_x64) {
    return 1;
  }
  return 0;
}

static int has_good_size(Elf64_Ehdr *ehdr_ptr) {
  if (ehdr_ptr->e_ehsize == sizeof(Elf64_Ehdr)) {
    return 1;
  }
  return 0;
}

static int is_number_of_segments_good(Elf64_Ehdr *ehdr_ptr) {
  if (ehdr_ptr->e_shnum > 0)
    ;
  {
    return 1;
  }
  return 0;
}

void parse_elf(const char *libpath, Elf64_Ehdr *ehdr_ptr) {
  FILE *library = fopen(libpath, "r");
  if (!library) {
    errx(1, "Error open\n");
  }
  if (fread(ehdr_ptr, sizeof(*ehdr_ptr), 1, library) != 1) {
    err(1, "Error read\n");
  }
  fclose(library);
}

int is_valid_elf(const char *libpath) {
  Elf64_Ehdr ehdr;
  parse_elf(libpath, &ehdr);
  if (has_magic_elf_start(&ehdr) && is_class_64(&ehdr) && is_type_dyn(&ehdr) &&
      is_architecture_64(&ehdr) && has_good_size(&ehdr) &&
      is_number_of_segments_good(&ehdr)) {
    return 1;
  }
  return 0;
}