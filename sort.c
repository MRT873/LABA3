#include "sort.h"
static int compare_items(const multistory_building *a, multistory_building *b, Sort_order order){
    if (order == SORT_ASCENDING) {
        return record_cmp_asc(a, b);
    }else{
    return record_cmp_desc(a,b);
    }
}
void bubble_sort(multistory_building *begin, multistory_building *end, Sort_order order){
    if (begin==NULL || end==NULL || end-begin<=1){
        return;
    }
    multistory_building *last = end;
    bool swaped = true;
    while(swaped){
        swaped=false;
        multistory_building *limit = vector_prev(last);
        for(multistory_building *it = begin; it != limit; it = vector_next(it)){
            multistory_building *next_it = vector_next(it);
            if (compare_items(it, next_it, order) > 0) {
                vector_swap(it, next_it);
                swaped = true;
            }
        }
        last = limit;
    }
}
static multistory_building* partition_hoare(multistory_building *begin, multistory_building *end, Sort_order order) {
    multistory_building pivot = *begin;
    multistory_building *i = begin;
    multistory_building *j = vector_prev(end);

    while (1) {
        while (compare_items(i, &pivot, order) < 0) {
            i = vector_next(i);
        }
        while (compare_items(j, &pivot, order) > 0) {
            j = vector_prev(j);
        }
        if (i >= j) {
            return j;
        }
        vector_swap(i, j);
        i = vector_next(i);
        j = vector_prev(j);
    }
}
void quick_sort(multistory_building *begin, multistory_building *end, Sort_order order) {
    if (begin == NULL || end == NULL || end - begin <= 1) {
        return;
    }
    multistory_building *p = partition_hoare(begin, end, order);
    quick_sort(begin, vector_next(p), order);
    quick_sort(vector_next(p), end, order);
}
void sort_vector(Vector *v, Sort_type type, Sort_order order) {
    if (v == NULL || vector_size(v) < 2) {
        return;
    }
    if (type == SORT_BUBBLE) {
        bubble_sort(vector_begin(v), vector_end(v), order);
    } else if (type == SORT_QUICK) {
        quick_sort(vector_begin(v),vector_end(v), order);
    }
}