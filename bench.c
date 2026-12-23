#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "vector.h"
#include "sort.h"
#include "io.h"

static double elapsed_ms(LARGE_INTEGER start, LARGE_INTEGER end,
                         LARGE_INTEGER freq) {
    return (double)(end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;
}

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

int main(void) {
    LARGE_INTEGER freq, t0, t1;
    QueryPerformanceFrequency(&freq);
    int sizes[] = {500, 1000, 1500, 2000, 2500,
                   3000, 4000, 5000, 6000, 8000};
    int n_sizes = sizeof(sizes) / sizeof(sizes[0]);
    int repeats = 5;
    srand(42);
    printf("algo,n,repeat,time_ms\n");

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

            QueryPerformanceCounter(&t0);
            sort_vector(&v_bubble, SORT_BUBBLE, SORT_ASCENDING);
            QueryPerformanceCounter(&t1);
            printf("bubble,%d,%d,%.4f\n", n, r, elapsed_ms(t0, t1, freq));

            QueryPerformanceCounter(&t0);
            sort_vector(&v_quick, SORT_QUICK, SORT_ASCENDING);
            QueryPerformanceCounter(&t1);
            printf("quick,%d,%d,%.4f\n", n, r, elapsed_ms(t0, t1, freq));

            vector_free(&v_bubble);
            vector_free(&v_quick);
            vector_free(&base);
        }
    }
    return 0;
}