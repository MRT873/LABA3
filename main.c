#include "cli.h"
#include "io.h"
#include "sort.h"
#include "vector.h"
#include <stdio.h>
#include <time.h>

int main(int argc, char **argv) {
    Cli_config cfg;
    if (!cli_parse(argc, argv, &cfg)) {
        return 1;
    }
    Vector v;
    vector_init(&v);

    if (cfg.mode == MODE_GENERATE) {
        io_generate_random(&v, cfg.count);
        if (cfg.output != NULL) {
            io_save_csv(cfg.output, &v);
        }
        io_print_table(&v, 10);
    } else if (cfg.mode == MODE_SORT) {
        if (cfg.input != NULL) {
            io_load_csv(cfg.input, &v);
        }
        clock_t start = clock();
        sort_vector(&v, cfg.algo, cfg.order);
        clock_t end = clock();
        double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Отсортировано %zu записей за %.4f сек\n", vector_size(&v), elapsed);
        if (cfg.output != NULL) {
            io_save_csv(cfg.output, &v);
        }
        io_print_table(&v, 10);
    }
    vector_free(&v);
    return 0;
}