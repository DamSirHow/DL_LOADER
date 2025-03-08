extern char *foo_by_calling_prog(void);
extern char *bar_by_calling_prog(void);

char *foo_exported(void) { return "foo"; }

char *bar_exported(void) { return "bar"; }

char *foo_imported(void) { return foo_by_calling_prog(); }

char *bar_imported(void) { return bar_by_calling_prog(); }
