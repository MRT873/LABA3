#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "vector.h"
#include "sort.h"
#include "io.h"
#define EOL "\n"

static Vector clone_vector(Vector *src) {
    Vector dst;
    vector_init(&dst);
    for (int i = 0; i < vector_size(src); i++) {
        if (vector_push_back(&dst, *vector_at(src, i)) != 0) {
            vector_free(&dst);
            break;
        }
    }
    return dst;
}

int main() {
    clock_t start, end;
    double time_ms;
    int sizes[] = {500, 1000, 1500, 2000, 2500, 3000, 4000, 5000, 6000, 8000};
    int n_sizes = sizeof(sizes) / sizeof(sizes[0]);
    int repeats = 5;
    srand(42);
    printf("algo,n,repeat,time_ms" EOL);

    for (int i = 0; i < n_sizes; i++) {
        int n = sizes[i];
        for (int r = 1; r <= repeats; r++) {
            Vector base;
            vector_init(&base);
            if (io_generate_random(&base, n) != 0) {
                vector_free(&base);
                return 1;
            }
            Vector v_bubble = clone_vector(&base);
            Vector v_quick = clone_vector(&base);
            if (vector_size(&v_bubble) != n || vector_size(&v_quick) != n) {
                vector_free(&v_bubble);
                vector_free(&v_quick);
                vector_free(&base);
                return 1;
            }
            start = clock();
            sort_vector(&v_bubble, SORT_BUBBLE, SORT_ASCENDING);
            end = clock();
            time_ms = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
            printf("bubble,%d,%d,%.4f" EOL, n, r, time_ms);

            start = clock();
            sort_vector(&v_quick, SORT_QUICK, SORT_ASCENDING);
            end = clock();
            time_ms = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
            printf("quick,%d,%d,%.4f" EOL, n, r, time_ms);

            vector_free(&v_bubble);
            vector_free(&v_quick);
            vector_free(&base);
        }
    }
    return 0;
}