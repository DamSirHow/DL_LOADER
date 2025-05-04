//Challenge 5
#include "relocations.h"


/// @brief Check if an address is within a segment
/// @param addr Address to check
/// @param segment Pointer to segment header
/// @return 1 if address is in segment, 0 otherwise
static int is_address_in_segment(uint64_t addr, Elf64_Phdr *segment) {
  return addr >= segment->p_vaddr &&
         addr < (segment->p_vaddr + segment->p_memsz);
}


/// @brief Find the segment containing a given address
/// @param addr Address to search for
/// @param segments Array of segment headers
/// @param count Number of segments
/// @return Pointer to segment if found, NULL otherwise
static Elf64_Phdr *find_segment_for_address(uint64_t addr, Elf64_Phdr *segments,
                                            int count) {
  for (int i = 0; i < count; i++) {
    if (is_address_in_segment(addr, &segments[i])) {
      return &segments[i];
    }
  }
  return NULL;
}


/// @brief Apply relocations for a loaded ELF file
/// @param base_addr Base address where the ELF is loaded
/// @param load_segments Array of loadable segments
/// @param load_count Number of loadable segments
/// @param library Opened ELF file
/// @param ehdr ELF header pointer
/// @return 1 on success, 0 on failure
int relocations(void *base_addr, Elf64_Phdr *load_segments, int load_count,
                FILE *library, Elf64_Ehdr *ehdr) {
  Elf64_Phdr phdr;
  uint64_t offset = 0;
  uint64_t size = 0;
  // Find the address of the .rela.dyn section
  for (int i = 0; i < ehdr->e_phnum; i++) {
    fseek(library, ehdr->e_phoff + i * sizeof(Elf64_Phdr), SEEK_SET);
    if (fread(&phdr, sizeof(Elf64_Phdr), 1, library) != 1) {
      return 0;
    }
    if (phdr.p_type == PT_DYNAMIC) {
      offset = phdr.p_offset;
      size = phdr.p_filesz;
      break;
    }
  }

  if (offset == 0 || size == 0) {
    return 0;
  }
  // Parse the section and verify
  Elf64_Dyn dyn;
  uint64_t rela_ent = sizeof(Elf64_Rela);
  fseek(library, phdr.p_offset, SEEK_SET);
  while (size >= sizeof(Elf64_Dyn)) {

    if (fread(&dyn, sizeof(Elf64_Dyn), 1, library) != 1) {
      return 0;
    }

    if (dyn.d_tag == DT_NULL) {
      break;
    }
    // Extract relocation table offset, size, and entry size
    switch (dyn.d_tag) {
    case DT_RELA:
      offset = dyn.d_un.d_ptr;
      break;
    case DT_RELASZ:
      size = dyn.d_un.d_val;
      break;
    case DT_RELAENT:
      rela_ent = dyn.d_un.d_val;
      break;
    }
    size -= sizeof(Elf64_Dyn);
  }

  if (!offset || !size || !rela_ent) {
    return 0;
  }
  // Loop over all entries and perform the relocation
  uint64_t num_entries = size / rela_ent;
  Elf64_Rela rela;

  fseek(library, offset, SEEK_SET);
  for (uint64_t i = 0; i < num_entries; i++) {
    if (fread(&rela, sizeof(Elf64_Rela), 1, library) != 1) {
      return 0;
    }

    if (rela.r_info != (uint64_t)R_X86_64_RELATIVE &&
        rela.r_info != (uint64_t)R_AARCH64_RELATIVE) {
      continue;
    }
    // Find the segment for the relocation address
    Elf64_Phdr *target_segment =
        find_segment_for_address(rela.r_offset, load_segments, load_count);
    if (!target_segment) {
      continue;
    }
    void *reloc_addr = (void *)((uint64_t)base_addr + rela.r_offset);
    // Temporarily add write permission if needed
    int needs_protection = !(target_segment->p_flags & PF_W);
    if (needs_protection) {
      if (mprotect((void *)((uint64_t)base_addr + target_segment->p_vaddr),
                   target_segment->p_memsz, PROT_READ | PROT_WRITE) == -1) {
        return 0;
      }
    }
    // Restore original memory protection if it was changed
    *(uint64_t *)reloc_addr = (uint64_t)base_addr + rela.r_addend;
    if (needs_protection) {
      int prot = PROT_READ;
      if (target_segment->p_flags & PF_X)
        prot |= PROT_EXEC;
      if (mprotect((void *)((uint64_t)base_addr + target_segment->p_vaddr),
                   target_segment->p_memsz, prot) == -1) {

        return 0;
      }
    }
  }

  return 1;
}