//Challenge 4 
#include "load_segments_memory.h"

/// @brief Load ELF segments into memory with correct permissions
/// @param load_segments Array of ELF program headers
/// @param count Number of segments
/// @param library Opened ELF file
/// @return Base address of mapped memory or NULL on failure
void *load_segments_memory(Elf64_Phdr *load_segments, int count,
                           FILE *library) {
  if (count == 0) {
    return NULL;
  }
  //recompute total size to be page aligned
  const long page_size = sysconf(_SC_PAGE_SIZE);
  uint64_t total_size = total_mem_load_size(load_segments, count);
  //printf("total_size: %lu\n", total_size);
  uint64_t quotient = (uint64_t)((total_size + page_size) / page_size);
  //printf("quotient: %lu\n", quotient);
    total_size = page_size * (quotient);
  void *mapping =
      mmap(0x0, total_size, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

  if (mapping == MAP_FAILED) {
    warn("Error mmap");
    return NULL;
  }
  // Calculate base address for relocation
  uint64_t base_address = (uint64_t)mapping - load_segments[0].p_vaddr;

  for (int i = 0; i < count; i++) {
    //readapt the offset and size to be page aligned at the real content start
    uint64_t page_offset = load_segments[i].p_vaddr % page_size;
    uint64_t real_vaddr = load_segments[i].p_vaddr - page_offset;
    uint64_t real_offset = load_segments[i].p_offset - page_offset;
    uint64_t real_size = load_segments[i].p_memsz + page_offset;
    uint64_t quotient = (uint64_t)(real_size / page_size);
    real_size = page_size * (quotient + 1);
    void *load_addr = (void *)(real_vaddr + base_address);
    if (mmap(load_addr, real_size, PROT_WRITE, MAP_FIXED | MAP_PRIVATE,
             fileno(library), real_offset) == MAP_FAILED) {
      warn("Error map segment %d", i);
      return NULL;
    }
  }
  for (int i = 0; i < count; i++) {
    //readapt the offset and size to be page aligned at the real content start
    uint64_t page_offset = load_segments[i].p_vaddr % page_size;
    uint64_t real_vaddr = load_segments[i].p_vaddr - page_offset;
    uint64_t real_size = load_segments[i].p_memsz + page_offset;
    uint64_t quotient = (uint64_t)(real_size / page_size);
    real_size = page_size * (quotient + 1);
    void *load_addr = (void *)(real_vaddr + base_address);
    //Set memory protections for a segment
    int prot = 0;
    if (load_segments[i].p_flags & PF_R) {
      prot |= PROT_READ;
    }
    if (load_segments[i].p_flags & PF_W) {
      prot |= PROT_WRITE;
    }
    if (load_segments[i].p_flags & PF_X) {
      prot |= PROT_EXEC;
    }

    if (mprotect(load_addr, real_size, prot) == -1) {
      warn("Error set protection segment %d", i);
      munmap(mapping, total_size);
      return NULL;
    }
  }

  return mapping;
}