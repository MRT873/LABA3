#include "cli.h"
#include <stdlib.h>
#include <string.h>
bool cli_parse(int argc, char **argv, Cli_config *cfg) {
    cfg->mode = MODE_SORT;
    cfg->count = 0;
    cfg->input = NULL;
    cfg->output = NULL;
    cfg->algo = SORT_QUICK;
    cfg->order = SORT_ASCENDING;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-g") == 0) {
            cfg->mode = MODE_GENERATE;
            cfg->count = (size_t)atoi(argv[++i]);
        } else if (strcmp(argv[i], "-s") == 0) {
            cfg->mode = MODE_SORT;
        } else if (strcmp(argv[i], "-i") == 0) {
            cfg->input = argv[++i];
        } else if (strcmp(argv[i], "-o") == 0) {
            cfg->output = argv[++i];
        } else if (strcmp(argv[i], "-a") == 0) {
            i++;
            cfg->algo = (strcmp(argv[i], "bubble") == 0) ? SORT_BUBBLE : SORT_QUICK;
        } else if (strcmp(argv[i], "-d") == 0) {
            i++;
            cfg->order = (strcmp(argv[i], "desc") == 0) ? SORT_DESCENDING : SORT_ASCENDING;
        }
    }
    return true;
}