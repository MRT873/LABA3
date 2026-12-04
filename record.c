#include <string.h>
#include "record.h"
int record_cmp_asc(const multistory_building *a, const multistory_building *b) {
    int cmp = strcmp(a->developer_name, b->developer_name);
    if (cmp != 0) {
        return cmp;
    }
    cmp = strcmp(a->microdistrict, b->microdistrict);
    if (cmp != 0) {
        return cmp;
    }
    if (a->type != b->type) {
        return (a->type > b->type) - (a->type < b->type);
    }
    if (a->build_year != b->build_year) {
    return (a->build_year > b->build_year) - (a->build_year < b->build_year);
    }
    if (a->has_elevator != b->has_elevator) {
        return (a->has_elevator > b->has_elevator) - (a->has_elevator < b->has_elevator);
    }
    if (a->has_chute != b->has_chute) {
        return (a->has_chute > b->has_chute) - (a->has_chute < b->has_chute);
    }
    if (a->flats_count != b->flats_count) {
        return (a->flats_count > b->flats_count) - (a->flats_count < b->flats_count);
    }
    if (a->floors_count != b->floors_count) {
        return (a->floors_count > b->floors_count) - (a->floors_count < b->floors_count);
    }
    if (a->average_area != b->average_area) {
            return (a->average_area > b->average_area) - (a->average_area < b->average_area);
        }
    return 0;
}
int record_cmp_desc(const multistory_building *a, const multistory_building *b) {
    return -record_cmp_asc(a, b);
}