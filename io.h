#pragma once
#include <stdbool.h>
#include <stddef.h>
#include "vector.h"
void io_generate_random(Vector *v, size_t count);
bool io_save_csv(const char *filename, const Vector *v);
bool io_load_csv(const char *filename, Vector *v);
void io_print_table(const Vector *v, size_t max_rows);