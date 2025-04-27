# 
# This Makefile is for the ISOS project and ensure compatibility with the CI.
# Make sure to include this file in your root Makefile (i.e., at the top-level of your repository).
#

# TODO
# Initialize this variable to point to the directory holding your header if any.
# Otherwise, the CI will consider the top-level directory.
INCLUDE_DIR=./include

# TODO
# Initialize this variable with a space separated list of the paths to the loader source files (not the library).
# You can use some make native function such as wildcard if you want.
SRC_FILES=./src/isos_loader.c ./src/main.c ./src/dl.c ./src/parser_elf.c ./src/load_segments_memory.c ./src/relocations.c

# TODO
# Uncomment this and initialize it to the correct path(s) to your source files if your project sources are not located in `src`.
#vpath %.c path/to/src

CC=gcc
CFLAGS = -Wall -Werror -fPIC -fvisibility=hidden
LDFLAGS = -shared -nostdlib

all: shared_library/libfoobar.so isos_loader

shared_library/foobar.o: shared_library/foobar.c
	$(CC) -c $(CFLAGS) $< -o $@

shared_library/libfoobar.so: shared_library/foobar.o
	$(CC) $(LDFLAGS) -Wl,-e,symbol_table -o $@ $^

isos_loader: $(SRC_FILES) shared_library/libfoobar.so
	$(CC) -Wl,-rpath=./shared_library -g -Wall -o $@ $(SRC_FILES) -I$(INCLUDE_DIR) -L./shared_library -lfoobar -lc 
# $(CC) -rdynamic -Wl,-rpath=./shared_library -Wall -o $@ $(SRC_FILES) -I$(INCLUDE_DIR) -L./shared_library -lfoobar


clean:
	rm -f shared_library/libfoobar.so shared_library/foobar.o isos_loader

.PHONY: all clean
