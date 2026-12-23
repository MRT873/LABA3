#pragma once
#include <stdio.h>
#include "vector.h"

int io_generate_random(Vector *v, int count);
int io_save_csv(FILE *out, Vector *v);
int io_load_csv(FILE *in, Vector *v);
void io_print_table(FILE *out, Vector *v);