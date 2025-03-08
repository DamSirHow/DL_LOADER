#include "foobar.h"
#include <stdio.h>

char *foo_exported(void);
char *bar_exported(void);

int main(void) {
  printf("%s\n%s\n", foo_exported(), bar_exported());
  return 0;
}
