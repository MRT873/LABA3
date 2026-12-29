#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "vector.h"
#include "record.h"
#include "sort.h"
#include "io.h"
#include "cli.h"
#define EOL "\n"
#include "cow.h"
static void test_vector() {
    Vector v;
    vector_init(&v);
    assert(vector_empty(&v));
    assert(vector_size(&v) == 0);

    multistory_building a = {0}, b = {0}, c = {0};
    a.build_year = 1990;
    b.build_year = 2000;
    c.build_year = 2010;
    assert(vector_push_back(&v, a) == 0);
    assert(vector_push_back(&v, c) == 0);
    assert(vector_insert(&v, 1, b) == 0);
    assert(vector_size(&v) == 3);
    assert(vector_at(&v, 1)->build_year == 2000);
    assert(vector_at(&v, 3) == NULL);

    multistory_building *it = vector_begin(&v);
    assert(it->build_year == 1990);
    it = vector_next(it);
    assert(it->build_year == 2000);
    it = vector_prev(it);
    assert(it->build_year == 1990);
    assert(vector_next(vector_at(&v, 2)) == vector_end(&v));

    vector_swap(vector_at(&v, 0), vector_at(&v, 2));
    assert(vector_at(&v, 0)->build_year == 2010);
    vector_erase(&v, 0);
    assert(vector_size(&v) == 2);
    assert(vector_at(&v, 0)->build_year == 2000);

    multistory_building *arr = vector_to_array(&v);
    assert(arr != NULL);
    Vector v2 = vector_from_array(arr, 2);
    assert(vector_size(&v2) == 2);
    assert(vector_at(&v2, 0)->build_year == 2000);
    free(arr);

    vector_pop_back(&v);
    assert(vector_size(&v) == 1);
    vector_clear(&v);
    assert(vector_empty(&v));
    vector_free(&v);
    vector_free(&v2);
}

static void test_record() {
    multistory_building a = {0}, b = {0};
    assert(record_cmp_asc(&a, &b) == 0);
    a.build_year = 1990;
    b.build_year = 2010;
    assert(record_cmp_asc(&a, &b) < 0);
    assert(record_cmp_desc(&a, &b) > 0);
    a.build_year = 2010;
    a.average_area = 40.25;
    b.average_area = 60.75;
    assert(record_cmp_asc(&a, &b) < 0);
    strcpy(a.developer_name, "B");
    strcpy(b.developer_name, "A");
    assert(record_cmp_asc(&a, &b) > 0);
}

static void test_sort() {
    Vector v;
    vector_init(&v);
    bubble_sort(&v, record_cmp_asc);
    quick_sort(&v, record_cmp_asc);
    assert(vector_empty(&v));

    multistory_building b = {0};
    int years[] = {2020, 1990, 2005, 1990, 2015};
    for (int i = 0; i < 5; i++) {
        b.build_year = years[i];
        assert(vector_push_back(&v, b) == 0);
    }
    bubble_sort(&v, record_cmp_asc);
    assert(vector_at(&v, 0)->build_year == 1990);
    assert(vector_at(&v, 4)->build_year == 2020);

    quick_sort(&v, record_cmp_desc);
    assert(vector_at(&v, 0)->build_year == 2020);
    assert(vector_at(&v, 4)->build_year == 1990);

    sort_vector(&v, SORT_QUICK, SORT_ASCENDING);
    for (int i = 1; i < vector_size(&v); i++)
        assert(record_cmp_asc(vector_at(&v, i - 1), vector_at(&v, i)) <= 0);

    sort_vector(&v, SORT_BUBBLE, SORT_DESCENDING);
    for (int i = 1; i < vector_size(&v); i++)
        assert(record_cmp_desc(vector_at(&v, i - 1), vector_at(&v, i)) <= 0);
    vector_free(&v);
}

static void test_io() {
    Vector v, v2;
    vector_init(&v);
    vector_init(&v2);
    assert(io_generate_random(&v, 10) == 0);
    assert(vector_size(&v) == 10);
    vector_at(&v, 0)->average_area = 47.26;
    vector_at(&v, 0)->has_elevator = true;
    vector_at(&v, 0)->has_chute = false;

    FILE *f = fopen("test_tmp.csv", "w");
    assert(f != NULL);
    assert(io_save_csv(f, &v) == 0);
    fclose(f);

    f = fopen("test_tmp.csv", "r");
    assert(f != NULL);
    assert(io_load_csv(f, &v2) == 0);
    assert(vector_size(&v2) == 10);
    for (int i = 0; i < 10; i++)
        assert(record_cmp_asc(vector_at(&v, i), vector_at(&v2, i)) == 0);
    fclose(f);

    f = fopen("test_tmp.txt", "w");
    assert(f != NULL);
    io_print_table(f, &v);
    fclose(f);

    f = fopen("test_tmp.txt", "r");
    assert(f != NULL);
    char line[256];
    assert(fgets(line, sizeof(line), f) != NULL);
    assert(fgets(line, sizeof(line), f) != NULL);
    assert(strstr(line, "47.26") != NULL);
    assert(strstr(line, "YES") != NULL);
    assert(strstr(line, "NO") != NULL);
    fclose(f);

    f = fopen("test_tmp.csv", "w");
    assert(f != NULL);
    fprintf(f, "A,B,1,2000" EOL);
    fclose(f);
    f = fopen("test_tmp.csv", "r");
    assert(f != NULL);
    assert(io_load_csv(f, &v2) != 0);
    fclose(f);

    remove("test_tmp.csv");
    remove("test_tmp.txt");
    vector_free(&v);
    vector_free(&v2);
}

static void test_cli() {
    Cli_config cfg;
    char *args1[] = {"lab", "-g", "100", "-o", "data.csv"};
    assert(cli_parse(5, args1, &cfg) == 0);
    assert(cfg.mode == MODE_GENERATE);
    assert(cfg.count == 100);
    assert(strcmp(cfg.output, "data.csv") == 0);

    char *args2[] = {"lab", "--sort", "--in=data.csv",
                     "--type=desc", "-a", "quick"};
    assert(cli_parse(6, args2, &cfg) == 0);
    assert(cfg.mode == MODE_SORT);
    assert(cfg.order == SORT_DESCENDING);
    assert(cfg.algo == SORT_QUICK);

    char *args3[] = {"lab", "-P", "--out=table.txt"};
    assert(cli_parse(3, args3, &cfg) == 0);
    assert(cfg.mode == MODE_PRINT);
    assert(strcmp(cfg.output, "table.txt") == 0);

    char *args4[] = {"lab", "-g", "abc"};
    assert(cli_parse(3, args4, &cfg) != 0);
    char *args5[] = {"lab", "-s", "-P"};
    assert(cli_parse(3, args5, &cfg) != 0);
}
static void test_cow(void) {
    CowVector a;
    assert(cow_init(&a) == 0);
    assert(cow_size(&a) == 0);
    assert(cow_refs(&a) == 1);

    multistory_building house = {0};
    house.build_year = 2000;

    assert(cow_push_back(&a, house) == 0);
    assert(cow_size(&a) == 1);

    CowVector b = cow_copy(&a);

    assert(cow_refs(&a) == 2);
    assert(cow_refs(&b) == 2);
    assert(cow_at(&a, 0) == cow_at(&b, 0));

    house.build_year = 2020;

    assert(cow_set(&b, 0, house) == 0);

    assert(cow_at(&a, 0)->build_year == 2000);
    assert(cow_at(&b, 0)->build_year == 2020);

    assert(cow_at(&a, 0) != cow_at(&b, 0));
    assert(cow_refs(&a) == 1);
    assert(cow_refs(&b) == 1);

    assert(cow_at(&a, 5) == NULL);
    assert(cow_set(&a, 5, house) != 0);

    CowVector c = cow_copy(&a);

    assert(cow_refs(&a) == 2);
    assert(cow_push_back(&c, house) == 0);
    assert(cow_size(&c) == 2);
    assert(cow_size(&a) == 1);

    cow_free(&a);
    cow_free(&b);
    cow_free(&c);
}
int main() {
    test_vector();
    test_record();
    test_sort();
    test_io();
    test_cli();
    test_cow();
    printf("OK" EOL);
    return 0;
}