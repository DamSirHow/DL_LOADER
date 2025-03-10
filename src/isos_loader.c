#include <argp.h>
#include <stdio.h>
#include <stdlib.h>
#include "dl.h"

static char doc[] = "Isos_loader";

static char args_doc[] = "";

static struct argp_option options[] = {
    {"help", 'h', 0, 0, "Help message"},
    {"library", 'l', "LIBRARY", 0, "Library to load"},
    {"function", 'f', "FUNCTION", 0, "Function to call"},
    {0}
};

struct arguments {
  char *library;
  char *function;
};

/* Parse a single option. */
static error_t parse_opt(int key, char *arg, struct argp_state *state) {
  struct arguments *arguments = state->input;

  switch (key) {
  case 'h':
    argp_state_help(state, stdout, ARGP_HELP_STD_HELP);
    break;

  case 'l':
    arguments->library = arg;
    break;

  case 'f':
    arguments->function = arg;
    break;
  case ARGP_KEY_ARG:
    if(state->arg_num == 0)
      argp_usage(state);
    arguments->library = arg;
  case ARGP_KEY_END:
    if (!arguments->library || !arguments->function)
      argp_usage(state);
    break;

  default:
    return ARGP_ERR_UNKNOWN;
  }
  return 0;
}

static struct argp argp = {options, parse_opt, args_doc, doc};

int main(int argc, char **argv) {
  struct arguments arguments = {0};
  void *handle;
  char *(*func)();

  argp_parse(&argp, argc, argv, 0, 0, &arguments);

  handle = my_dlopen(arguments.library);
  if (!handle) {
    fprintf(stderr, "ERROR\n");
    exit(EXIT_FAILURE);
  }

  *(void **) (&func) = my_dlsym(handle, arguments.function);

  func();
  char *res= func(); 
  printf("string : %s\n", res);

  return EXIT_SUCCESS;
}
