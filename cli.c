
#include "cli.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdint.h>

bool cli_parse(int argc, char **argv, Cli_config *cfg) {
    if (cfg == NULL) {
        return false;
    }

    cfg->mode = MODE_SORT;
    cfg->count = 0;
    cfg->input = NULL;
    cfg->output = NULL;
    cfg->algo = SORT_BUBBLE;
    cfg->order = SORT_ASCENDING;

    bool action_selected = false;

    for (int i = 1; i < argc; i++) {

        // Генерация записей
        if (strcmp(argv[i], "-g") == 0 ||
            strcmp(argv[i], "--generate") == 0) {

            if (i + 1 >= argc || argv[i + 1][0] == '-') {
                printf("Ошибка: укажите количество записей.\n");
                return false;
            }

            errno = 0;
            char *end;
            unsigned long long count = strtoull(argv[++i], &end, 10);

            if (errno != 0 || *end != '\0' ||
                count > SIZE_MAX) {
                printf("Ошибка: неправильное количество записей.\n");
                return false;
            }

            cfg->mode = MODE_GENERATE;
            cfg->count = (size_t)count;
            action_selected = true;
        }

        // Сортировка
        else if (strcmp(argv[i], "-s") == 0 ||
                 strcmp(argv[i], "--sort") == 0) {

            cfg->mode = MODE_SORT;
            action_selected = true;
        }

        // Отдельный вывод таблицы
        else if (strcmp(argv[i], "-P") == 0 ||
                 strcmp(argv[i], "--print") == 0) {

            cfg->mode = MODE_PRINT;
            action_selected = true;
        }

        // Входной файл
        else if (strcmp(argv[i], "-i") == 0 ||
                 strcmp(argv[i], "--in") == 0) {

            if (i + 1 >= argc) {
                printf("Ошибка: укажите входной файл.\n");
                return false;
            }

            cfg->input = argv[++i];
        }

        // Выходной файл
        else if (strcmp(argv[i], "-o") == 0 ||
                 strcmp(argv[i], "--out") == 0) {

            if (i + 1 >= argc) {
                printf("Ошибка: укажите выходной файл.\n");
                return false;
            }

            cfg->output = argv[++i];
        }

        // Алгоритм сортировки
        else if (strcmp(argv[i], "-a") == 0 ||
                 strcmp(argv[i], "--algo") == 0) {

            if (i + 1 >= argc) {
                printf("Ошибка: укажите алгоритм сортировки.\n");
                return false;
            }

            const char *algo = argv[++i];

            if (strcmp(algo, "bubble") == 0) {
                cfg->algo = SORT_BUBBLE;
            }
            else if (strcmp(algo, "quick") == 0) {
                cfg->algo = SORT_QUICK;
            }
            else {
                printf("Ошибка: неизвестный алгоритм '%s'.\n", algo);
                return false;
            }
        }

        // Направление сортировки
        else if (strcmp(argv[i], "-t") == 0 ||
                 strcmp(argv[i], "--type") == 0 ||
                 strcmp(argv[i], "-d") == 0) {

            if (i + 1 >= argc) {
                printf("Ошибка: укажите направление сортировки.\n");
                return false;
            }

            const char *order = argv[++i];

            if (strcmp(order, "asc") == 0) {
                cfg->order = SORT_ASCENDING;
            }
            else if (strcmp(order, "desc") == 0) {
                cfg->order = SORT_DESCENDING;
            }
            else {
                printf("Ошибка: используйте asc или desc.\n");
                return false;
            }
        }

        else {
            printf("Ошибка: неизвестный параметр '%s'.\n", argv[i]);
            return false;
        }
    }

    if (!action_selected) {
        printf("Ошибка: не указан режим работы.\n");
        return false;
    }

    if ((cfg->mode == MODE_SORT || cfg->mode == MODE_PRINT) && cfg->input == NULL) {
        printf("Ошибка: необходимо указать входной файл (-i).\n");
        return false;
    }

    return true;
}
