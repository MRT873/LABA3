#include "vector.h"
#include <stdlib.h>
#include <limits.h>

static int vector_grow(Vector *v) {
    int new_cap;
    if (v->capacity == 0)
        new_cap = 4;
    else {
        if (v->capacity > INT_MAX / 2)
            return 1;
        new_cap = v->capacity * 2;
    }
    if ((size_t)new_cap > (size_t)-1 / sizeof(multistory_building))
        return 1;
    multistory_building *tmp;
    if (v->data == NULL) {
        tmp = malloc(new_cap * sizeof(multistory_building));
    }
    else {
        tmp = realloc(v->data, new_cap * sizeof(multistory_building));
    }    
    if (tmp == NULL)
        return 1;
    v->data = tmp;
    v->capacity = new_cap;
    return 0;
}

void vector_init(Vector *v) {
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
}

void vector_free(Vector *v) {
    free(v->data);
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
}

int vector_size(const Vector *v) {
    return v->size;
}

bool vector_empty(const Vector *v) {
    return v->size == 0;
}

multistory_building *vector_begin(Vector *v) {
    return v->data;
}

multistory_building *vector_end(Vector *v) {
    if (v->data == NULL)
        return NULL;
    return v->data + v->size;
}

multistory_building *vector_next(multistory_building *it) {
    return it + 1;
}

multistory_building *vector_prev(multistory_building *it) {
    return it - 1;
}

multistory_building *vector_at(Vector *v, int index) {
    if (index < 0 || index >= v->size)
        return NULL;
    return &v->data[index];
}

int vector_push_back(Vector *v, multistory_building item) {
    if (v->size == v->capacity) {
        if (vector_grow(v) != 0)
            return 1;
    }
    v->data[v->size] = item;
    v->size++;
    return 0;
}

void vector_pop_back(Vector *v) {
    if (v->size > 0)
        v->size--;
}

int vector_insert(Vector *v, int index, multistory_building item) {
    if (index < 0 || index > v->size)
        return 1;
    if (v->size == v->capacity) {
        if (vector_grow(v) != 0)
            return 1;
    }
    for (int i = v->size; i > index; i--)
        v->data[i] = v->data[i - 1];
    v->data[index] = item;
    v->size++;
    return 0;
}

void vector_erase(Vector *v, int index) {
    if (index < 0 || index >= v->size)
        return;
    for (int i = index; i < v->size - 1; i++)
        v->data[i] = v->data[i + 1];
    v->size--;
}

void vector_swap(multistory_building *a, multistory_building *b) {
    multistory_building tmp = *a;
    *a = *b;
    *b = tmp;
}

void vector_clear(Vector *v) {
    v->size = 0;
}

Vector vector_from_array(const multistory_building *arr, int count) {
    Vector v;
    vector_init(&v);
    for (int i = 0; i < count; i++) {
        if (vector_push_back(&v, arr[i]) != 0) {
            vector_free(&v);
            break;
        }
    }
    return v;
}

multistory_building *vector_to_array(const Vector *v) {
    if (v->size == 0)
        return NULL;
    multistory_building *arr = malloc(v->size * sizeof(multistory_building));
    if (arr == NULL)
        return NULL;
    for (int i = 0; i < v->size; i++)
        arr[i] = v->data[i];
    return arr;
}