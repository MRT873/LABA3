#pragma once
#include "sort.h"

typedef enum {
    MODE_GENERATE,
    MODE_SORT,
    MODE_PRINT
} Cli_mode;

typedef struct {
    Cli_mode mode;
    int count;
    const char *input;
    const char *output;
    Sort_type algo;
    Sort_order order;
} Cli_config;

int cli_parse(int argc, char **argv, Cli_config *cfg);