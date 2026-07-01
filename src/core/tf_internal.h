#ifndef TF_INTERNAL_H
#define TF_INTERNAL_H

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "terraflux/tf_errors.h"

#define TF_ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))

void *tf_malloc(size_t n);
void *tf_calloc(size_t count, size_t size);
void *tf_realloc(void *p, size_t n);
void  tf_free(void *p);

char *tf_strdup(const char *s);

#endif
