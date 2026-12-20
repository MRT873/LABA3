#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "vector.h"
#include "record.h"
#include "sort.h"
#include "io.h"

static double elapsed_ms(LARGE_INTEGER start, LARGE_INTEGER end, LARGE_INTEGER freq) {
    return (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)freq.QuadPart;
}

static Vector clone_vector(const Vector *src) {
    Vector dst;
    vector_init(&dst);
    for (size_t i = 0; i < vector_size(src); ++i) {
        vector_push_back(&dst, *vector_at((Vector *)src, i));
    }
    return dst;
}

int main(void) {
    LARGE_INTEGER freq;
    QueryPerformanceFrequency(&freq);
    const size_t sizes[] = {500, 1000, 1500, 2000, 2500, 3000, 4000, 5000, 6000, 8000};
    const size_t n_sizes = sizeof(sizes) / sizeof(sizes[0]);
    const int repeats = 5;

    srand(42);
    printf("algo,n,repeat,time_ms\n");

    for (size_t s = 0; s < n_sizes; ++s) {
        size_t n = sizes[s];
        for (int r = 1; r <= repeats; ++r) {
            Vector base;
            vector_init(&base);
            io_generate_random(&base, n);

            Vector v_bubble = clone_vector(&base);
            LARGE_INTEGER t0, t1;
            QueryPerformanceCounter(&t0);
            sort_vector(&v_bubble, SORT_BUBBLE, SORT_ASCENDING);
            QueryPerformanceCounter(&t1);
            printf("bubble,%zu,%d,%.4f\n", n, r, elapsed_ms(t0, t1, freq));
            vector_free(&v_bubble);

            Vector v_quick = clone_vector(&base);
            QueryPerformanceCounter(&t0);
            sort_vector(&v_quick, SORT_QUICK, SORT_ASCENDING);
            QueryPerformanceCounter(&t1);
            printf("quick,%zu,%d,%.4f\n", n, r, elapsed_ms(t0, t1, freq));
            vector_free(&v_quick);

            vector_free(&base);
        }
    }

    return 0;
}