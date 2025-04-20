#pragma once


typedef struct{
    const char* name;
    void * address;
} dyn_sym;

typedef struct{
    int size;
    dyn_sym *symbols;
} dyn_sym_tab;

extern const char *foo_exported(void);

extern const char *bar_exported(void);

//extern char *foo_imported(void);

//extern char *bar_imported(void);

