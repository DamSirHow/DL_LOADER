// Challenge 2
#include "parser_elf.h"

// Challenge 2
/// @brief Check ELF magic number at start
/// @param ehdr_ptr Pointer to ELF header
/// @return 1 if magic is correct, 0 otherwise
static int has_magic_elf_start(Elf64_Ehdr *ehdr_ptr) {
  if (ehdr_ptr->e_ident[0] == ELFMAG0 && ehdr_ptr->e_ident[1] == ELFMAG1 &&
      ehdr_ptr->e_ident[2] == ELFMAG2 && ehdr_ptr->e_ident[3] == ELFMAG3) {
    return 1;
  }
  return 0;
}

// Challenge 2
/// @brief Check if ELF is 64-bit
/// @param ehdr_ptr Pointer to ELF header
/// @return 1 if 64-bit, 0 otherwise
static int is_class_64(Elf64_Ehdr *ehdr_ptr) {
  if (ehdr_ptr->e_ident[4] == ELFCLASS64) {
    return 1;
  }
  return 0;
}
// Challenge 2
/// @brief Check if ELF type is DYN (shared object)
/// @param ehdr_ptr Pointer to ELF header
/// @return 1 if type is ET_DYN, 0 otherwise
static int is_type_dyn(Elf64_Ehdr *ehdr_ptr) {
  if (ehdr_ptr->e_type == ET_DYN)
    ;
  {
    return 1;
  }
  return 0;
}
// Challenge 2
/// @brief Check if ELF architecture is x86_64
/// @param ehdr_ptr Pointer to ELF header
/// @return 1 if architecture is x86_64, 0 otherwise
static int is_architecture_64(Elf64_Ehdr *ehdr_ptr) {
  if (ehdr_ptr->e_machine == ET_x64) {
    return 1;
  }
  return 0;
}
// Challenge 2
/// @brief Check if ELF header size is correct
/// @param ehdr_ptr Pointer to ELF header
/// @return 1 if size is correct, 0 otherwise
static int has_good_size(Elf64_Ehdr *ehdr_ptr) {
  if (ehdr_ptr->e_ehsize == sizeof(Elf64_Ehdr)) {
    return 1;
  }
  return 0;
}
// Challenge 2
/// @brief Check if number of section headers is positive
/// @param ehdr_ptr Pointer to ELF header
/// @return 1 if number is positive, 0 otherwise
static int is_number_of_segments_good(Elf64_Ehdr *ehdr_ptr) {
  if (ehdr_ptr->e_shnum > 0)
    ;
  {
    return 1;
  }
  return 0;
}
// Challenge 3
/// @brief Check if program header entry size is correct
/// @param ehdr Pointer to ELF header
/// @return 1 if size is correct, 0 otherwise
static int has_good_ph_size(Elf64_Ehdr *ehdr) {
  return ehdr->e_phentsize == sizeof(Elf64_Phdr);
}
// Challenge 3
/// @brief Verify first PT_LOAD segment covers program headers
/// @param phdr_ptr Pointer to first PT_LOAD program header
/// @param ehdr_ptr Pointer to ELF header
/// @return 1 if valid, 0 otherwise
static int verify_first_load_segment(Elf64_Phdr *phdr_ptr,
                                     Elf64_Ehdr *ehdr_ptr) {
  return phdr_ptr->p_offset <= ehdr_ptr->e_phoff &&
         phdr_ptr->p_filesz >=
             ehdr_ptr->e_phoff + (ehdr_ptr->e_phnum * sizeof(Elf64_Phdr));
}
// Challenge 3
/// @brief Verify PT_LOAD segments are in ascending order
/// @param load_segments Array of PT_LOAD program headers
/// @param count Number of loadable segments
/// @return 1 if order is valid, 0 otherwise
static int verify_load_segments_order(Elf64_Phdr *load_segments, int count) {
  for (int i = 1; i < count; i++) {
    if (load_segments[i].p_vaddr <= load_segments[i - 1].p_vaddr) {
      return 0;
    }
  }
  return 1;
}
// Challenge 3
/// @brief Verify PT_LOAD segments do not overlap
/// @param load_segments Array of PT_LOAD program headers
/// @param count Number of loadable segments
/// @return 1 if no overlap, 0 otherwise
static int verify_load_segments_overlap(Elf64_Phdr *load_segments, int count) {
  for (int i = 0; i < count - 1; i++) {
    uint64_t end = load_segments[i].p_vaddr + load_segments[i].p_memsz;
    if (end > load_segments[i + 1].p_vaddr) {
      return 0;
    }
  }
  return 1;
}
// Challenge 3
/// @brief Compute total memory size needed for all loadable segments
/// @param load_segments Array of PT_LOAD program headers
/// @param count Number of loadable segments
/// @return Total memory size needed
uint64_t total_mem_load_size(Elf64_Phdr *load_segments, int count) {
  if (count == 0)
    return 0;

  uint64_t start = load_segments[0].p_vaddr;
  uint64_t end =
      load_segments[count - 1].p_vaddr + load_segments[count - 1].p_memsz;

  return end - start;
}

/// @brief Parse ELF header from file
/// @param library Opened ELF file
/// @param ehdr_ptr Pointer to ELF header struct
void parse_elf(FILE *library, Elf64_Ehdr *ehdr_ptr) {
  if (fread(ehdr_ptr, sizeof(*ehdr_ptr), 1, library) != 1) {
    fclose(library);
    err(1, "Error read\n");
  }
}
// Challenge 3
/// @brief Parse and verify program headers, fill load_segments array
/// @param library Opened ELF file
/// @param ehdr_ptr Pointer to ELF header struct
/// @param load_segments Array to fill with loadable segments
/// @return Number of PT_LOAD segments, 0 on error
int parse_and_verify_program_headers(FILE *library, Elf64_Ehdr *ehdr_ptr,
                                     Elf64_Phdr *load_segments) {

  if (!has_good_ph_size(ehdr_ptr)) {
    warnx("Error size program header");
    return 0;
  }
  // tmp elf64_pdr to initalize after the tab
  Elf64_Phdr *phdr = malloc(sizeof(Elf64_Phdr));
  if (!phdr) {
    free(phdr);
    warn("Error pointer phdr");
    return 0;
  }
  // pt load tab loading
  int load_segments_counter = 0;
  for (int i = 0; i < ehdr_ptr->e_phnum; i++) {
    // parsing the program header
    fseek(library, ehdr_ptr->e_phoff + i * sizeof(Elf64_Phdr), SEEK_SET);
    if (fread(phdr, sizeof(Elf64_Phdr), 1, library) != 1) {
      free(phdr);
      warn("error read");
      return 0;
    }
    if (phdr->p_type == PT_LOAD) {
      load_segments[load_segments_counter] = *phdr;
      load_segments_counter++;
    }
  }
  free(phdr);

  if (load_segments_counter == 0) {
    warnx("No PT_LOAD segments");
    return 0;
  }
  // verifications
  if (!verify_first_load_segment(&load_segments[0], ehdr_ptr)) {
    warnx("First PT_LOAD segment doesn't span program headers");
    return 0;
  }
  if (!verify_load_segments_order(load_segments, load_segments_counter)) {
    warnx("PT_LOAD segments not in ascending order");
    return 0;
  }
  if (!verify_load_segments_overlap(load_segments, load_segments_counter)) {
    warnx("PT_LOAD segments overlap");
    return 0;
  }
  return load_segments_counter;
}
// Challenge 2
/// @brief Check if ELF file is valid (magic, class, type, arch, size, segments)
/// @param library Opened ELF file
/// @param ehdr_ptr Pointer to ELF header struct
/// @return 1 if valid, 0 otherwise
int is_valid_elf(FILE *library, Elf64_Ehdr *ehdr_ptr) {
  parse_elf(library, ehdr_ptr);
  if (!(has_magic_elf_start(ehdr_ptr) && is_class_64(ehdr_ptr) &&
        is_type_dyn(ehdr_ptr) && is_architecture_64(ehdr_ptr) &&
        has_good_size(ehdr_ptr) && is_number_of_segments_good(ehdr_ptr))) {
    return 0;
  }
  return 1;
}