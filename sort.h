#pragma once
#include "vector.h"
typedef enum{
    SORT_BUBBLE,
    SORT_QUICK
}Sort_type;
typedef enum{
    SORT_ASCENDING,
    SORT_DESCENDING
}Sort_order;
void bubble_sort(multistory_building *begin, multistory_building *end, Sort_order order);
void quick_sort(multistory_building *begin, multistory_building *end, Sort_order order);
void sort_vector(Vector *v, Sort_type type, Sort_order order);
