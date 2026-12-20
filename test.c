#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vector.h"
#include "record.h"
#include "sort.h"
#include "io.h"

static void test_vector_basic(void) {
    Vector v;
    vector_init(&v);
    assert(vector_empty(&v));
    assert(vector_size(&v) == 0);

    multistory_building b = {0};
    b.build_year = 2005;
    b.flats_count = 100;

    vector_push_back(&v, b);
    assert(vector_size(&v) == 1);
    assert(!vector_empty(&v));
    assert(vector_at(&v, 0)->build_year == 2005);

    vector_pop_back(&v);
    assert(vector_empty(&v));
    vector_free(&v);
}

static void test_vector_iterators_and_ops(void) {
    Vector v;
    vector_init(&v);
    multistory_building a = {0}, b = {0}, c = {0};
    a.build_year = 1990;
    b.build_year = 2000;
    c.build_year = 2010;

    vector_push_back(&v, a);
    vector_push_back(&v, c);
    vector_insert(&v, 1, b);

    multistory_building *it = vector_begin(&v);
    assert(it->build_year == 1990);
    it = vector_next(it);
    assert(it->build_year == 2000);
    it = vector_prev(it);
    assert(it->build_year == 1990);
    assert(vector_next(vector_next(vector_next(it))) == vector_end(&v));

    vector_erase(&v, 0);
    assert(vector_size(&v) == 2);
    assert(vector_at(&v, 0)->build_year == 2000);

    vector_swap(vector_at(&v, 0), vector_at(&v, 1));
    assert(vector_at(&v, 0)->build_year == 2010);

    multistory_building *arr = vector_to_array(&v);
    Vector v2 = vector_from_array(arr, vector_size(&v));
    assert(vector_size(&v2) == 2);
    assert(vector_at(&v2, 0)->build_year == 2010);

    free(arr);
    vector_clear(&v);
    assert(vector_empty(&v));
    vector_free(&v);
    vector_free(&v2);
}

static void test_sort_and_edges(void) {
    Vector v;
    vector_init(&v);

    quick_sort(vector_begin(&v), vector_end(&v), record_cmp_asc);
    bubble_sort(vector_begin(&v), vector_end(&v), record_cmp_asc);
    assert(vector_empty(&v));

    multistory_building a = {0}, b = {0}, c = {0};
    a.build_year = 2020;
    b.build_year = 1990;
    c.build_year = 2005;
    vector_push_back(&v, a);
    vector_push_back(&v, b);
    vector_push_back(&v, c);

    quick_sort(vector_begin(&v), vector_end(&v), record_cmp_asc);
    assert(vector_at(&v, 0)->build_year == 1990);
    assert(vector_at(&v, 1)->build_year == 2005);
    assert(vector_at(&v, 2)->build_year == 2020);

    bubble_sort(vector_begin(&v), vector_end(&v), record_cmp_desc);
    assert(vector_at(&v, 0)->build_year == 2020);
    assert(vector_at(&v, 1)->build_year == 2005);
    assert(vector_at(&v, 2)->build_year == 1990);

    sort_vector(&v, SORT_QUICK, SORT_ASCENDING);
    assert(vector_at(&v, 0)->build_year == 1990);
    assert(vector_at(&v, 2)->build_year == 2020);

    vector_free(&v);
}

static void test_io(void) {
    const char *path = "test_tmp.csv";
    remove(path);

    Vector out, in;
    vector_init(&out);
    vector_init(&in);

    assert(!io_load_csv(path, &in));

    io_generate_random(&out, 5);
    assert(io_save_csv(path, &out));
    assert(io_load_csv(path, &in));
    assert(vector_size(&in) == 5);
    assert(vector_at(&in, 0)->build_year == vector_at(&out, 0)->build_year);

    vector_free(&out);
    vector_free(&in);
    remove(path);
}

int main(void) {
    test_vector_basic();
    test_vector_iterators_and_ops();
    test_sort_and_edges();
    test_io();
    printf("OK\n");
    return 0;
}