#include "core/tf_internal.h"

void *tf_malloc(size_t n)
{
    if (n == 0)
        return NULL;
    return malloc(n);
}

void *tf_calloc(size_t count, size_t size)
{
    if (count == 0 || size == 0)
        return NULL;
    return calloc(count, size);
}

void *tf_realloc(void *p, size_t n)
{
    return realloc(p, n);
}

void tf_free(void *p)
{
    free(p);
}

char *tf_strdup(const char *s)
{
    size_t n;
    char  *d;

    if (!s)
        return NULL;
    n = strlen(s) + 1;
    d = tf_malloc(n);
    if (!d)
        return NULL;
    memcpy(d, s, n);
    return d;
}
