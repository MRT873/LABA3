#pragma once
#include <stddef.h>
#include <stdbool.h>
#include "record.h"
typedef struct{
    multistory_building *data;
    size_t size;
    size_t capacity;
}Vector;
void vector_init(Vector *v);
void vector_free(Vector *v);

size_t vector_size(const Vector *v);
bool vector_empty(const Vector *v);

multistory_building* vector_begin(Vector *v);
multistory_building* vector_end(Vector *v);
multistory_building* vector_next(multistory_building *it);
multistory_building* vector_prev(multistory_building *it);
multistory_building* vector_at(Vector *v, size_t index);

void vector_push_back (Vector *v,multistory_building item);
void vector_pop_back(Vector *v);
void vector_insert(Vector *v, size_t index, multistory_building item);
void vector_erase(Vector *v, size_t index);
void vector_clear(Vector *v);
void vector_swap(multistory_building *a, multistory_building *b);

Vector vector_from_array(const multistory_building *arr, size_t count);
multistory_building* vector_to_array(const Vector *v);
