#pragma once
#include <stdbool.h>
#include "sort.h"

typedef enum {
    CLI_MODE_NONE,
    CLI_MODE_HELP,
    CLI_MODE_GENERATE,
    CLI_MODE_SORT
} Cli_mode;

typedef struct {
    Cli_mode mode;
    size_t generate_count;
    size_t print_limit;
    const char *input_file;
    const char *output_file;
    Sort_type sort_type;
    Sort_order sort_order;
} Cli_config;
void cli_print_help(const char *prog_name);
bool cli_parse(int argc, char **argv, Cli_config *cfg);