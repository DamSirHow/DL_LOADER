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

static int has_good_ph_size(Elf64_Ehdr *ehdr) {
  return ehdr->e_phentsize == sizeof(Elf64_Phdr);
}

static int verify_first_load_segment(Elf64_Phdr *phdr_ptr,
                                     Elf64_Ehdr *ehdr_ptr) {
  return phdr_ptr->p_offset <= ehdr_ptr->e_phoff &&
         phdr_ptr->p_filesz >=
             ehdr_ptr->e_phoff + (ehdr_ptr->e_phnum * sizeof(Elf64_Phdr));
}

static int verify_load_segments_order(Elf64_Phdr *load_segments, int count) {
  for (int i = 1; i < count; i++) {
    if (load_segments[i].p_vaddr <= load_segments[i - 1].p_vaddr) {
      return 0;
    }
  }
  return 1;
}

static int verify_load_segments_overlap(Elf64_Phdr *load_segments, int count) {
  for (int i = 0; i < count - 1; i++) {
    uint64_t end = load_segments[i].p_vaddr + load_segments[i].p_memsz;
    if (end > load_segments[i + 1].p_vaddr) {
      return 0;
    }
  }
  return 1;
}

uint64_t total_mem_load_size(Elf64_Phdr *load_segments, int count) {
  if (count == 0)
    return 0;

  uint64_t start = load_segments[0].p_vaddr;
  uint64_t end =
      load_segments[count - 1].p_vaddr + load_segments[count - 1].p_memsz;

  return end - start;
}

void parse_elf(FILE *library, Elf64_Ehdr *ehdr_ptr) {
  if (fread(ehdr_ptr, sizeof(*ehdr_ptr), 1, library) != 1) {
    fclose(library);
    err(1, "Error read\n");
  }
}

int parse_and_verify_program_headers(FILE *library, Elf64_Ehdr *ehdr_ptr) {
  if (!has_good_ph_size(ehdr_ptr)) {
    warnx("Error size program header");
    return 0;
  }
  Elf64_Phdr *phdr = malloc(sizeof(Elf64_Phdr));
  if (!phdr) {
    free(phdr);
    warn("Error pointer phdr");
    return 0;
  }
  if (ehdr_ptr->e_phnum == 0 || ehdr_ptr->e_phnum > 65535) {
    free(phdr);
    warnx("Invalid number of program headers");
    return 0;
  }
  Elf64_Phdr *load_segments = malloc(ehdr_ptr->e_phnum * sizeof(Elf64_Phdr));

  if (!load_segments) {
    free(phdr);
    free(load_segments);
    warn("Error pointer load segments");
    return 0;
  }
  int load_segments_counter = 0;
  for (int i = 0; i < ehdr_ptr->e_phnum; i++) {
    fseek(library, ehdr_ptr->e_phoff + i * sizeof(Elf64_Phdr), SEEK_SET);
    if (fread(phdr, sizeof(Elf64_Phdr), 1, library) != 1) {
      free(phdr);
      free(load_segments);
      warn("error read");
      return 0;
    }
    if (phdr->p_type == PT_LOAD) {
      load_segments[load_segments_counter] = *phdr;
      load_segments_counter++;
    }
  }
  if (load_segments_counter == 0) {
    free(phdr);
    free(load_segments);
    warnx("No PT_LOAD segments");
    return 0;
  }
  if (!verify_first_load_segment(&load_segments[0], ehdr_ptr)) {
    free(phdr);
    free(load_segments);
    warnx("First PT_LOAD segment doesn't span program headers");
    return 0;
  }
  if (!verify_load_segments_order(load_segments, load_segments_counter)) {
    free(phdr);
    free(load_segments);
    warnx("PT_LOAD segments not in ascending order");
    return 0;
  }
  if (!verify_load_segments_overlap(load_segments, load_segments_counter)) {
    free(phdr);
    free(load_segments);
    warnx("PT_LOAD segments overlap");
    return 0;
  }

  free(phdr);
  free(load_segments);
  return 1;
}

int is_valid_elf(const char *libpath) {
  FILE *library = fopen(libpath, "r");
  if (!library) {
    errx(1, "Error open\n");
  }
  Elf64_Ehdr ehdr;
  parse_elf(library, &ehdr);
  if (!(has_magic_elf_start(&ehdr) && is_class_64(&ehdr) &&
        is_type_dyn(&ehdr) && is_architecture_64(&ehdr) &&
        has_good_size(&ehdr) && is_number_of_segments_good(&ehdr))) {
    fclose(library);
    return 0;
  }
  int ph_check = parse_and_verify_program_headers(library, &ehdr);
  fclose(library);
  return ph_check;
}