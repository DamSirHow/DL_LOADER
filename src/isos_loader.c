//Challenge 1

#include "dl.h"
#include <argp.h>
#include <stdio.h>
#include <stdlib.h>

static char doc[] = "Isos_loader";

static char args_doc[] = "";

static struct argp_option options[] = {
    {"help", 'h', 0, 0, "Help message",0},
    {"library", 'l', "LIBRARY", 0, "Library to load",0},
    {"functions", 'f', "FUNCTIONS", 0, "Functions to call",0},
    {0}};

struct arguments {
  char *library;
  char **functions;
  int nb_functions;
};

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
    arguments->functions = malloc(sizeof(char *));
    if (!arguments->functions) {
      argp_failure(state, 1, ENOMEM, "Memory allocation failed");
      return ENOMEM;
    }
    arguments->nb_functions = 0;
    arguments->functions[arguments->nb_functions] = arg;
    arguments->nb_functions++;
    while (state->next < state->argc && state->argv[state->next][0] != '-') {
      char **tmp = realloc(arguments->functions,
                           (arguments->nb_functions + 1) * sizeof(char *));
      if (!tmp) {
        free(arguments->functions);
        argp_failure(state, 1, ENOMEM, "Memory reallocation failed");
        return ENOMEM;
      }
      arguments->functions = tmp;
      arguments->functions[arguments->nb_functions] = state->argv[state->next];
      arguments->nb_functions++;
      state->next++;
    }
    break;
  case ARGP_KEY_ARG:
    if (state->arg_num == 0)
      argp_usage(state);
    arguments->library = arg;
    break;
  case ARGP_KEY_END:
    if (!arguments->library || arguments->nb_functions == 0)
      argp_usage(state);
    break;

  default:
    return ARGP_ERR_UNKNOWN;
  }
  return 0;
}

static struct argp argp = {
  .options = options,
  .parser = parse_opt,
  .args_doc = args_doc,
  .doc = doc,
  .children = NULL,
  .help_filter = NULL,
  .argp_domain = NULL
};

/// @brief Loads a library and executes the functions given as options (main function)
int main(int argc, char **argv) {
  struct arguments arguments = {0};
  void *handle;
  char *(*func)();

  argp_parse(&argp, argc, argv, 0, 0, &arguments);
  handle = my_dlopen(arguments.library);
  if (!handle) {
    err(EXIT_FAILURE,"ERROR");
  }

  // Call each requested function
  for (int i = 0; i < arguments.nb_functions; i++) {
    *(void **)(&func) = my_dlsym(handle, arguments.functions[i]);
    if (!func) {
      warnx("ERROR: Cannot find function %s\n",
              arguments.functions[i]);
      continue;
    }
    char *res = func();
    printf("Function %s:\n---> %s\n", arguments.functions[i], res);
  }
  if (arguments.functions) {
    free(arguments.functions);
  }
  return EXIT_SUCCESS;
}
