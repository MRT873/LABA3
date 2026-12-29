#pragma once
#include "vector.h"
typedef struct CowData CowData;

typedef struct {
    CowData *data;
} CowVector;

int cow_init(CowVector *v);
CowVector cow_copy(const CowVector *v);
int cow_push_back(CowVector *v, multistory_building value);
int cow_set(CowVector *v, int index, multistory_building value);
const multistory_building *cow_at(const CowVector *v, int index);
int cow_size(const CowVector *v);
int cow_refs(const CowVector *v);
void cow_free(CowVector *v);