
#include "cli.h"
#include "io.h"
#include "sort.h"
#include "vector.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char **argv) {

    // Разбираем параметры командной строки
    Cli_config cfg;

    if (!cli_parse(argc, argv, &cfg)) {
        return 1;
    }

    // Инициализируем генератор случайных чисел
    srand((unsigned int)time(NULL));

    // Создаем вектор
    Vector v;
    vector_init(&v);

    int status = 0;

    // РЕЖИМ 1: ГЕНЕРАЦИЯ
    if (cfg.mode == MODE_GENERATE) {

        io_generate_random(&v, cfg.count);

        printf("Сгенерировано записей: %zu\n", vector_size(&v));

        if (cfg.output != NULL) {

            if (!io_save_csv(cfg.output, &v)) {
                printf("Ошибка сохранения файла.\n");
                status = 1;
            }
            else {
                printf("Данные сохранены в файл: %s\n", cfg.output);
            }
        }

        io_print_table(&v, 10);
    }

    // РЕЖИМ 2: СОРТИРОВКА
    else if (cfg.mode == MODE_SORT) {

        if (!io_load_csv(cfg.input, &v)) {
            printf("Ошибка загрузки данных.\n");
            status = 1;
        }
        else {

            clock_t start = clock();

            sort_vector(&v, cfg.algo, cfg.order);

            clock_t end = clock();

            double elapsed =
                (double)(end - start) / CLOCKS_PER_SEC;

            printf("Отсортировано записей: %zu\n",
                vector_size(&v));

            printf("Время сортировки: %.6f сек\n", elapsed);

            if (cfg.output != NULL) {

                if (!io_save_csv(cfg.output, &v)) {
                    printf("Ошибка сохранения файла.\n");
                    status = 1;
                }
                else {
                    printf("Результат сохранен в: %s\n", cfg.output);
                }
            }

            io_print_table(&v, 10);
        }
    }

    // РЕЖИМ 3: ОТДЕЛЬНЫЙ ВЫВОД
    else if (cfg.mode == MODE_PRINT) {

        if (!io_load_csv(cfg.input, &v)) {
            printf("Ошибка загрузки данных.\n");
            status = 1;
        }
        else {

            printf("Содержимое файла: %s\n", cfg.input);

            io_print_table(&v, vector_size(&v));
        }
    }

    // Освобождаем память
    vector_free(&v);

    return status;
}
