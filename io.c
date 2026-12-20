
#include "io.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Банк названий застройщиков
static const char *developers[] = {
    "СтройИнвест",
    "ГородСтрой",
    "ДомКомфорт",
    "Новострой",
    "Мегаполис",
    "ЖилСтрой",
    "РегионДом",
    "СтройГрупп",
    "Новый Дом",
    "Архитектура"
};

// Банк названий микрорайонов
static const char *microdistricts[] = {
    "Центральный",
    "Северный",
    "Южный",
    "Западный",
    "Восточный",
    "Солнечный",
    "Зеленый",
    "Молодежный",
    "Парковый",
    "Лесной"
};

// Генерация случайных записей
void io_generate_random(Vector *v, size_t count) {

    size_t developers_count =
        sizeof(developers) / sizeof(developers[0]);

    size_t districts_count =
        sizeof(microdistricts) / sizeof(microdistricts[0]);

    for (size_t i = 0; i < count; i++) {

        multistory_building b = {0};

        // Случайный застройщик
        strcpy(b.developer_name,
               developers[rand() % developers_count]);

        // Случайный микрорайон
        strcpy(b.microdistrict,
               microdistricts[rand() % districts_count]);

        // Тип дома
        b.type = rand() % 3;

        // Год постройки
        b.build_year = 1970 + rand() % 56;

        // Наличие лифта
        b.has_elevator = rand() % 2;

        // Наличие мусоропровода
        b.has_chute = rand() % 2;

        // Количество квартир
        b.flats_count = 10 + rand() % 200;

        // Количество этажей
        b.floors_count = 1 + rand() % 25;

        // Средняя площадь квартиры
        b.average_area = 25 + rand() % 75;

        vector_push_back(v, b);
    }
}

// Сохранение записей в CSV
bool io_save_csv(const char *filename, const Vector *v) {

    FILE *f = fopen(filename, "w");

    if (!f) {
        printf("Ошибка: не удалось открыть файл для записи.\n");
        return false;
    }

    for (size_t i = 0; i < vector_size(v); i++) {

        multistory_building *b =
            vector_at((Vector *)v, i);

        if (fprintf(f,
            "%s,%s,%d,%d,%d,%d,%d,%d,%.1f\n",
            b->developer_name,
            b->microdistrict,
            b->type,
            b->build_year,
            b->has_elevator,
            b->has_chute,
            b->flats_count,
            b->floors_count,
            b->average_area) < 0) {

            fclose(f);
            return false;
        }
    }

    if (fclose(f) != 0) {
        return false;
    }

    return true;
}

// Загрузка записей из CSV
bool io_load_csv(const char *filename, Vector *v) {

    FILE *f = fopen(filename, "r");

    if (!f) {
        printf("Ошибка: не удалось открыть входной файл.\n");
        return false;
    }

    char line[256];

    while (fgets(line, sizeof(line), f)) {

        multistory_building b = {0};

        int type;
        int elev;
        int chute;

        int result = sscanf(line,
            "%63[^,],%63[^,],%d,%d,%d,%d,%d,%d,%lf",
            b.developer_name,
            b.microdistrict,
            &type,
            &b.build_year,
            &elev,
            &chute,
            &b.flats_count,
            &b.floors_count,
            &b.average_area);

        // Проверяем, что считаны все 9 полей
        if (result != 9) {
            printf("Предупреждение: некорректная строка CSV пропущена.\n");
            continue;
        }

        // Проверяем допустимость значений
        if (type < 0 || type > 2 ||
            (elev != 0 && elev != 1) ||
            (chute != 0 && chute != 1)) {

            printf("Предупреждение: некорректные данные пропущены.\n");
            continue;
        }

        b.type = (House_type)type;
        b.has_elevator = elev;
        b.has_chute = chute;

        vector_push_back(v, b);
    }

    bool read_ok = !ferror(f);

    fclose(f);

    return read_ok;
}

// Преобразование типа дома в текст
static const char *get_house_type(House_type type) {

    switch (type) {
        case panel_house:
            return "Panel";

        case brick_house:
            return "Brick";

        case monolith_house:
            return "Monolith";

        default:
            return "Unknown";
    }
}

// Вывод таблицы
void io_print_table(const Vector *v, size_t max_rows) {

    size_t n = vector_size(v);

    if (n > max_rows) {
        n = max_rows;
    }

    printf("\n");
    printf("===============================================================================================\n");

    printf("%-20s %-16s %-10s %-7s %-10s %-10s %-8s %-8s %-10s\n",
        "Developer",
        "District",
        "Type",
        "Year",
        "Elevator",
        "Chute",
        "Flats",
        "Floors",
        "Area");

    printf("===============================================================================================\n");

    for (size_t i = 0; i < n; i++) {

        multistory_building *b =
            vector_at((Vector *)v, i);

        printf("%-20s %-16s %-10s %-7d %-10s %-10s %-8d %-8d %-10.1f\n",
            b->developer_name,
            b->microdistrict,
            get_house_type(b->type),
            b->build_year,
            b->has_elevator ? "YES" : "NO",
            b->has_chute ? "YES" : "NO",
            b->flats_count,
            b->floors_count,
            b->average_area);
    }

    printf("===============================================================================================\n");

    printf("Показано записей: %zu из %zu\n\n",
        n, vector_size(v));
}
