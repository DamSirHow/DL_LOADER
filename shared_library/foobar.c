#include <stddef.h>
#include <stdio.h>
// char *foo_by_calling_prog(void);
// char *bar_by_calling_prog(void);

typedef struct {
  const char *name;
  void *address;
} dyn_sym;

/*typedef struct {
  int size;
  dyn_sym *symbols;
} dyn_sym_tab;*/

const char *foo_exported(void) { return "foo"; }

const char *bar_exported(void) { return "bar"; }

// char *foo_imported(void) { return foo_by_calling_prog(); }

// char *bar_imported(void) { return bar_by_calling_prog(); }


dyn_sym symbol_table[] = {
    { .name = "foo_exported", .address = foo_exported },
    { .name = "bar_exported", .address = bar_exported },
    { .name = NULL, .address = NULL }
};

/*const dyn_sym_tab symbol_table={
    .size = 2,
    .symbols = symbols
};*/