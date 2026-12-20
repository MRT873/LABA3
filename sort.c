#include "sort.h"

void bubble_sort(multistory_building *begin, multistory_building *end, RecordComparator cmp) {
    if (!begin || !end || begin >= end) return;
    size_t n = (size_t)(end - begin);
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = 0; j + 1 < n - i; ++j) {
            if (cmp(&begin[j], &begin[j + 1]) > 0) {
                vector_swap(&begin[j], &begin[j + 1]);
            }
        }
    }
}

static void quick_sort_impl(multistory_building *lo, multistory_building *hi, RecordComparator cmp) {
    if (lo >= hi) return;
    multistory_building pivot = lo[(hi - lo) / 2];
    multistory_building *i = lo;
    multistory_building *j = hi;
    while (i <= j) {
        while (cmp(i, &pivot) < 0) ++i;
        while (cmp(j, &pivot) > 0) --j;
        if (i <= j) {
            vector_swap(i, j);
            ++i;
            if (j == lo) break;
            --j;
        }
    }
    if (lo < j) quick_sort_impl(lo, j, cmp);
    if (i < hi) quick_sort_impl(i, hi, cmp);
}
void quick_sort(multistory_building *begin, multistory_building *end, RecordComparator cmp) {
    if (!begin || !end || begin >= end) return;
    quick_sort_impl(begin, end - 1, cmp);
}
void sort_vector(Vector *v, Sort_type type, Sort_order order) {
    RecordComparator cmp = (order == SORT_ASCENDING) ? record_cmp_asc : record_cmp_desc;
    if (type == SORT_BUBBLE) {
        bubble_sort(vector_begin(v), vector_end(v), cmp);
    } else {
        quick_sort(vector_begin(v), vector_end(v), cmp);
    }
}