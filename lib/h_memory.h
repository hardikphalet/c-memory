#ifndef H_MEMORY_H
#define H_MEMORY_H

#include "./debug_log.h"
#include <stdalign.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/mman.h>
#include <unistd.h>

void *_Nullable malloc(size_t size);
void free(void *_Nullable p);
void *_Nullable calloc(size_t n, size_t size);
void *_Nullable realloc(void *_Nullable p, size_t size);
void *_Nullable reallocarray(void *_Nullable p, size_t n, size_t size);

#endif
