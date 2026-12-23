#include "io.h"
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

int io_generate_random(Vector *v, int count) {
    int n = sizeof(developers) / sizeof(developers[0]);
    int m = sizeof(microdistricts) / sizeof(microdistricts[0]);
    for (int i = 0; i < count; i++) {
        multistory_building b;
        strcpy(b.developer_name, developers[rand() % n]);
        strcpy(b.microdistrict, microdistricts[rand() % m]);
        b.type = rand() % 3;
        b.build_year = 1970 + rand() % 57;
        b.has_elevator = rand() % 2;
        b.has_chute = rand() % 2;
        b.flats_count = 10 + rand() % 200;
        b.floors_count = 1 + rand() % 25;
        b.average_area = 25.0 + (rand() % 7500) / 100.0;
        if (vector_push_back(v, b) != 0)
            return 1;
    }
    return 0;
}

int io_save_csv(FILE *out, Vector *v) {
    for (int i = 0; i < vector_size(v); i++) {
        multistory_building *b = vector_at(v, i);
        if (fprintf(out, "%s,%s,%d,%d,%d,%d,%d,%d,%.17g\n",
            b->developer_name, b->microdistrict, b->type,
            b->build_year, b->has_elevator, b->has_chute,
            b->flats_count, b->floors_count, b->average_area) < 0)
            return 1;
    }
    return 0;
}

int io_load_csv(FILE *in, Vector *v) {
    char line[256];
    while (fgets(line, sizeof(line), in) != NULL) {
        multistory_building b;
        int type, elev, chute;
        char extra;
        int result = sscanf(line, "%63[^,],%63[^,],%1d,%4d,%1d,%1d,%9d,%9d,%lf %c",
            b.developer_name, b.microdistrict, &type,
            &b.build_year, &elev, &chute,
            &b.flats_count, &b.floors_count, &b.average_area, &extra);
        if (result != 9)
            return 1;
        if (type > 2 || elev > 1 || chute > 1)
            return 1;
        if (b.build_year < 1000 || b.flats_count <= 0 ||
            b.floors_count <= 0 || !(b.average_area > 0))
            return 1;
        b.type = type;
        b.has_elevator = elev;
        b.has_chute = chute;
        if (vector_push_back(v, b) != 0)
            return 1;
    }
    if (ferror(in))
        return 1;
    return 0;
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

static void print_name(FILE *out, const char *name) {
    int width = 0;
    int i = 0;
    while (name[i] != '\0' && width < 18) {
        unsigned char c = name[i];
        fputc(name[i], out);
        i++;
        if (c >= 192) {
            while ((unsigned char)name[i] >= 128 &&
                   (unsigned char)name[i] < 192) {
                fputc(name[i], out);
                i++;
            }
        }
        width++;
    }
    for (int j = width; j < 19; j++)
        fputc(' ', out);
}

void io_print_table(FILE *out, Vector *v) {
    print_name(out, "Developer");
    print_name(out, "District");
    fprintf(out, "%-10s %-6s %-9s %-7s %-7s %-7s %-9s\n",
        "Type", "Year", "Elevator", "Chute", "Flats", "Floors", "Area");
    for (int i = 0; i < vector_size(v); i++) {
        multistory_building *b = vector_at(v, i);
        print_name(out, b->developer_name);
        print_name(out, b->microdistrict);
        fprintf(out, "%-10s %-6d %-9s %-7s %-7d %-7d %-9.2f\n",
            get_house_type(b->type), b->build_year,
            b->has_elevator ? "YES" : "NO",
            b->has_chute ? "YES" : "NO",
            b->flats_count, b->floors_count, b->average_area);
    }
}