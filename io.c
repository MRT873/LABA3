#include "io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
void io_generate_random(Vector *v, size_t count) {

    size_t developers_count =
        sizeof(developers) / sizeof(developers[0]);

    size_t districts_count =
        sizeof(microdistricts) / sizeof(microdistricts[0]);

    for (size_t i = 0; i < count; i++) {

        multistory_building b = {0};
        strcpy(b.developer_name,
               developers[rand() % developers_count]);
        strcpy(b.microdistrict,
               microdistricts[rand() % districts_count]);
        b.type = rand() % 3;

        b.build_year = 1970 + rand() % 56;

        b.has_elevator = rand() % 2;

        b.has_chute = rand() % 2;

        b.flats_count = 10 + rand() % 200;

        b.floors_count = 1 + rand() % 25;

        b.average_area = 25 + rand() % 75;

        vector_push_back(v, b);
    }
}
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
}bool io_load_csv(const char *filename, Vector *v) {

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

        b.type = (House_type)type;
        b.has_elevator = elev;
        b.has_chute = chute;

        vector_push_back(v, b);
    }

    bool read_ok = !ferror(f);

    fclose(f);

    return read_ok;
}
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
void io_print_table(const Vector *v, size_t max_rows) {

    size_t n = vector_size(v);

    if (n > max_rows) {
        n = max_rows;
    }
    printf("\n");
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
