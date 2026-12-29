#pragma once
#include <stdbool.h>

typedef enum {
    panel_house,
    brick_house,
    monolith_house
} House_type;

typedef struct {
    char developer_name[64];
    char microdistrict[64];
    House_type type;
    int build_year;
    bool has_elevator;
    bool has_chute;
    int flats_count;
    int floors_count;
    double average_area;
} multistory_building;



int record_cmp_asc(const multistory_building *a, const multistory_building *b);
int record_cmp_desc(const multistory_building *a, const multistory_building *b);