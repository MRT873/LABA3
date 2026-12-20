#pragma once
#include "vector.h"

typedef int (*RecordComparator)(const multistory_building *a, const multistory_building *b);

typedef enum {
    SORT_BUBBLE,
    SORT_QUICK
} Sort_type;

typedef enum {
    SORT_ASCENDING,
    SORT_DESCENDING
} Sort_order;

void bubble_sort(multistory_building *begin, multistory_building *end, RecordComparator cmp);
void quick_sort(multistory_building *begin, multistory_building *end, RecordComparator cmp);
void sort_vector(Vector *v, Sort_type type, Sort_order order);