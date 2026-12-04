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