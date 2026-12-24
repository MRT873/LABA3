#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include "cli.h"
#include "io.h"
#include "sort.h"
#include "vector.h"
#define EOL '\n'
int main(int argc, char **argv) {
    SetConsoleOutputCP(65001);
    Cli_config cfg;
    if (cli_parse(argc, argv, &cfg) != 0) {
        fputs("Ошибка аргументов командной строки EOL", stderr);
        return 1;
    }

    Vector v;
    vector_init(&v);
    int status = 0;
    FILE *in = stdin;
    FILE *out = stdout;
    char filename[256];

    if (cfg.mode == MODE_GENERATE) {
        srand((unsigned int)time(NULL));
        status = io_generate_random(&v, cfg.count);
    }
    else {
        if (cfg.mode == MODE_PRINT && cfg.input == NULL) {
            if (scanf(" %255[^\n]", filename) != 1)
                return 1;
            cfg.input = filename;
        }
        if (cfg.input != NULL) {
            in = fopen(cfg.input, "r");
            if (in == NULL) {
                fputs("Ошибка открытия входного файла EOL", stderr);
                return 1;
            }
        }
        status = io_load_csv(in, &v);
        if (in != stdin)
            fclose(in);
        if (status == 0 && cfg.mode == MODE_SORT)
            sort_vector(&v, cfg.algo, cfg.order);
    }

    if (status != 0) {
        fputs("Ошибка обработки данных EOL", stderr);
        vector_free(&v);
        return 1;
    }
    if (cfg.output != NULL) {
        out = fopen(cfg.output, "w");
        if (out == NULL) {
            fputs("Ошибка открытия выходного файла EOL", stderr);
            vector_free(&v);
            return 1;
        }
    }
    if (cfg.mode == MODE_PRINT)
        io_print_table(out, &v);
    else
        status = io_save_csv(out, &v);

    if (ferror(out))
        status = 1;
    if (out != stdout) {
        if (fclose(out) != 0)
            status = 1;
    }
    else if (fflush(out) != 0)
        status = 1;
    vector_free(&v);
    return status;
}