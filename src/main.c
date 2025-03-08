#include "foobar.h"
#include <stdio.h>

char *foo_by_calling_prog(void) { return "foo_main"; }

char *bar_by_calling_prog(void) { return "bar_main"; }

int main(void) {
  printf("%s\n%s\n", foo_exported(), bar_exported());
  printf("%s\n%s\n", foo_imported(), bar_imported());
  return 0;
}
