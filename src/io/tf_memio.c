#include "tf_io_internal.h"
#include "core/tf_internal.h"

typedef struct tf_memio {
    uint8_t *data;
    size_t   len;
    size_t   cap;
    int      owned;
} tf_memio;

tf_status tf_memio_init(tf_memio *m, size_t initial_cap)
{
    if (!m)
        return TF_ERR_INVALID_ARG;
    m->data = tf_malloc(initial_cap ? initial_cap : 256);
    if (!m->data)
        return TF_ERR_NO_MEMORY;
    m->len = 0;
    m->cap = initial_cap ? initial_cap : 256;
    m->owned = 1;
    return TF_OK;
}

tf_status tf_memio_append(tf_memio *m, const void *src, size_t n)
{
    size_t need;
    uint8_t *p;

    if (!m || (!src && n))
        return TF_ERR_INVALID_ARG;
    need = m->len + n;
    if (need > m->cap) {
        size_t nc = m->cap * 2;
        while (nc < need)
            nc *= 2;
        p = tf_realloc(m->data, nc);
        if (!p)
            return TF_ERR_NO_MEMORY;
        m->data = p;
        m->cap = nc;
    }
    memcpy(m->data + m->len, src, n);
    m->len += n;
    return TF_OK;
}

uint8_t *tf_memio_release(tf_memio *m, size_t *out_len)
{
    uint8_t *d;
    if (!m)
        return NULL;
    d = m->data;
    if (out_len)
        *out_len = m->len;
    m->data = NULL;
    m->len = m->cap = 0;
    return d;
}

void tf_memio_free(tf_memio *m)
{
    if (!m)
        return;
    tf_free(m->data);
    m->data = NULL;
    m->len = m->cap = 0;
}
