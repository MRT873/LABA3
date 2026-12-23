#include "cli.h"
#include <string.h>
#include <limits.h>

int cli_parse(int argc, char **argv, Cli_config *cfg) {
    cfg->count = 0;
    cfg->input = NULL;
    cfg->output = NULL;
    cfg->algo = SORT_BUBBLE;
    cfg->order = SORT_ASCENDING;
    int selected = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-g") == 0 || strcmp(argv[i], "--generate") == 0) {
            if (i + 1 >= argc || selected)
                return 1;
            i++;
            int count = 0;
            if (argv[i][0] == '\0')
                return 1;
            for (int j = 0; argv[i][j] != '\0'; j++) {
                if (argv[i][j] < '0' || argv[i][j] > '9')
                    return 1;
                int digit = argv[i][j] - '0';
                if (count > (INT_MAX - digit) / 10)
                    return 1;
                count = count * 10 + digit;
            }
            cfg->mode = MODE_GENERATE;
            cfg->count = count;
            selected = 1;
        }
        else if (strcmp(argv[i], "-s") == 0 || strcmp(argv[i], "--sort") == 0) {
            if (selected)
                return 1;
            cfg->mode = MODE_SORT;
            selected = 1;
        }
        else if (strcmp(argv[i], "-P") == 0 || strcmp(argv[i], "--print") == 0) {
            if (selected)
                return 1;
            cfg->mode = MODE_PRINT;
            selected = 1;
        }
        else if (strcmp(argv[i], "-i") == 0 || strcmp(argv[i], "--in") == 0) {
            if (i + 1 >= argc)
                return 1;
            i++;
            cfg->input = argv[i];
        }
        else if (strncmp(argv[i], "--in=", 5) == 0) {
            cfg->input = argv[i] + 5;
        }
        else if (strcmp(argv[i], "-o") == 0 || strcmp(argv[i], "--out") == 0) {
            if (i + 1 >= argc)
                return 1;
            i++;
            cfg->output = argv[i];
        }
        else if (strncmp(argv[i], "--out=", 6) == 0) {
            cfg->output = argv[i] + 6;
        }
        else if (strcmp(argv[i], "-a") == 0 || strcmp(argv[i], "--algo") == 0) {
            if (i + 1 >= argc)
                return 1;
            i++;
            if (strcmp(argv[i], "bubble") == 0)
                cfg->algo = SORT_BUBBLE;
            else if (strcmp(argv[i], "quick") == 0)
                cfg->algo = SORT_QUICK;
            else
                return 1;
        }
        else if (strcmp(argv[i], "-t") == 0 || strcmp(argv[i], "--type") == 0) {
            if (i + 1 >= argc)
                return 1;
            i++;
            if (strcmp(argv[i], "A") == 0 || strcmp(argv[i], "asc") == 0)
                cfg->order = SORT_ASCENDING;
            else if (strcmp(argv[i], "D") == 0 || strcmp(argv[i], "desc") == 0)
                cfg->order = SORT_DESCENDING;
            else
                return 1;
        }
        else if (strcmp(argv[i], "--type=asc") == 0)
            cfg->order = SORT_ASCENDING;
        else if (strcmp(argv[i], "--type=desc") == 0)
            cfg->order = SORT_DESCENDING;
        else
            return 1;
    }
    if (selected == 0)
        return 1;
    return 0;
}