#include "vector.h"
#include <stdlib.h>
#include <string.h>
static void vector_grow(Vector *v){
    size_t new_cap;
    if (v->capacity == 0) {
        new_cap = 4;
    } else {
        new_cap = v->capacity * 2;
    }
    v->data = realloc(v->data, new_cap * sizeof(multistory_building));
    v->capacity = new_cap;
}
void vector_init(Vector *v){
    v->data=NULL;
    v->size=0;
    v->capacity=0;
}
void vector_free(Vector *v) {
    free(v->data);
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
}
size_t vector_size(const Vector *v) {
    return v->size;
}

bool vector_empty(const Vector *v) {
    return v->size == 0;
}
multistory_building* vector_begin(Vector *v) {
    if (v == NULL) {
        return NULL;
    }
    return v->data;
}
multistory_building* vector_end(Vector *v) {
    if (v->data != NULL) {
    return v->data + v->size;
} else {
    return NULL;
}
}
multistory_building* vector_next(multistory_building *it) {
    return it + 1;
}

multistory_building* vector_prev(multistory_building *it) {
    return it - 1;
}

multistory_building* vector_at(Vector *v, size_t index){
    if (index < v->size){
        return &v->data[index];
    }else{
        return NULL;
    }
}
void vector_push_back(Vector *v, multistory_building item) {
    if (v->size == v->capacity) {
        vector_grow(v);
    }
    v->data[v->size++] = item;
}
void vector_pop_back(Vector *v) {
    if (v->size > 0) {
        v->size--;
    }
}
void vector_insert(Vector *v, size_t index, multistory_building item) {
    if (index > v->size) return;
    if (v->size == v->capacity) {
        vector_grow(v);
    }
    memmove(&v->data[index + 1], &v->data[index], (v->size - index) * sizeof(multistory_building));
    v->data[index] = item;
    v->size++;
}

void vector_erase(Vector *v, size_t index) {
    if (index >= v->size) return;
    memmove(&v->data[index], &v->data[index + 1], (v->size - index - 1) * sizeof(multistory_building));
    v->size--;
}
void vector_clear(Vector *v) {
    v->size = 0;
}

void vector_swap(multistory_building *a, multistory_building *b) {
    multistory_building tmp = *a;
    *a = *b;
    *b = tmp;
}
multistory_building *vector_to_array(const Vector *v) {
    if (v == NULL || v->data == NULL || v->size == 0) {
        return NULL;
    }

    multistory_building *arr = malloc(v->size * sizeof(*arr));
    if (arr == NULL) {
        return NULL;
    }

    memcpy(arr, v->data, v->size * sizeof(*arr));
    return arr;
}
Vector vector_from_array(const multistory_building *arr, size_t count) {
    Vector v;
    vector_init(&v);
    if (count > 0 && arr != NULL) {
        v.data = malloc(count * sizeof(multistory_building));
        memcpy(v.data, arr, count * sizeof(multistory_building));
        v.size = count;
        v.capacity = count;
    }
    return v;
}