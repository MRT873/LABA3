#pragma once
#include "record.h"

typedef struct {
    multistory_building *data;
    int size;
    int capacity;
} Vector;

void vector_init(Vector *v);
void vector_free(Vector *v);
int vector_size(const Vector *v);
bool vector_empty(const Vector *v);

multistory_building *vector_begin(Vector *v);
multistory_building *vector_end(Vector *v);
multistory_building *vector_next(multistory_building *it);
multistory_building *vector_prev(multistory_building *it);
multistory_building *vector_at(Vector *v, int index);

int vector_push_back(Vector *v, multistory_building item);
void vector_pop_back(Vector *v);
int vector_insert(Vector *v, int index, multistory_building item);
void vector_erase(Vector *v, int index);
void vector_swap(multistory_building *a, multistory_building *b);
void vector_clear(Vector *v);

Vector vector_from_array(const multistory_building *arr, int count);
multistory_building *vector_to_array(const Vector *v);