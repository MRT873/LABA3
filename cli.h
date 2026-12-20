
#pragma once

#include <stdbool.h>
#include "sort.h"

typedef enum {
    MODE_GENERATE,
    MODE_SORT,
    MODE_PRINT
} Cli_mode;

typedef struct {
    Cli_mode mode;
    size_t count;
    const char *input;
    const char *output;
    Sort_type algo;
    Sort_order order;
} Cli_config;

bool cli_parse(int argc, char **argv, Cli_config *cfg);
