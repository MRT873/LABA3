#include "sort.h"

void bubble_sort(Vector *v, RecordComparator cmp) {
    int n = vector_size(v);
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            multistory_building *a = vector_at(v, j);
            multistory_building *b = vector_at(v, j + 1);
            if (cmp(a, b) > 0) {
                vector_swap(a, b);
                swapped = true;
            }
        }
        if (!swapped)
            break;
    }
}

static void quick_sort_impl(Vector *v, int first, int last, RecordComparator cmp) {
    int i = first;
    int j = last;
    multistory_building pivot = *vector_at(v, first + (last - first) / 2);
    while (i <= j) {
        while (cmp(vector_at(v, i), &pivot) < 0)
            i++;
        while (cmp(vector_at(v, j), &pivot) > 0)
            j--;
        if (i <= j) {
            vector_swap(vector_at(v, i), vector_at(v, j));
            i++;
            j--;
        }
    }
    if (first < j)
        quick_sort_impl(v, first, j, cmp);
    if (i < last)
        quick_sort_impl(v, i, last, cmp);
}

void quick_sort(Vector *v, RecordComparator cmp) {
    int n = vector_size(v);
    if (n > 1)
        quick_sort_impl(v, 0, n - 1, cmp);
}

void sort_vector(Vector *v, Sort_type type, Sort_order order) {
    RecordComparator cmp;
    if (order == SORT_ASCENDING)
        cmp = record_cmp_asc;
    else
        cmp = record_cmp_desc;
    if (type == SORT_BUBBLE)
        bubble_sort(v, cmp);
    else
        quick_sort(v, cmp);
}