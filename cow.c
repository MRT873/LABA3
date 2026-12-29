#include <stdlib.h>
#include "cow.h"
struct CowData {
    Vector vector;
    int refs;
};
int cow_init(CowVector *v) {
    v->data = malloc(sizeof(CowData));
    if (v->data == NULL)
        return 1;

    vector_init(&v->data->vector);
    v->data->refs = 1;

    return 0;
}

CowVector cow_copy(const CowVector *v) {
    CowVector copy;
    copy.data = v->data;
    copy.data->refs++;

    return copy;
}

static int cow_detach(CowVector *v) {
    if (v->data->refs == 1)
        return 0;

    CowVector tmp;

    if (cow_init(&tmp) != 0)
        return 1;

    for (int i = 0; i < vector_size(&v->data->vector); i++) {
        if (vector_push_back(&tmp.data->vector,
            *vector_at(&v->data->vector, i)) != 0) {
            cow_free(&tmp);
            return 1;
        }
    }

    v->data->refs--;
    v->data = tmp.data;

    return 0;
}

int cow_push_back(CowVector *v, multistory_building value) {
    if (cow_detach(v) != 0)
        return 1;

    return vector_push_back(&v->data->vector, value);
}

int cow_set(CowVector *v, int index, multistory_building value) {
    if (index < 0 || index >= cow_size(v))
        return 1;

    if (cow_detach(v) != 0)
        return 1;

    *vector_at(&v->data->vector, index) = value;

    return 0;
}

const multistory_building *cow_at(const CowVector *v, int index) {
    return vector_at(&v->data->vector, index);
}

int cow_size(const CowVector *v) {
    return vector_size(&v->data->vector);
}

int cow_refs(const CowVector *v) {
    return v->data->refs;
}

void cow_free(CowVector *v) {
    if (v->data == NULL)
        return;

    v->data->refs--;

    if (v->data->refs == 0) {
        vector_free(&v->data->vector);
        free(v->data);
    }

    v->data = NULL;
}