#include "serialize/tf_serialize_internal.h"
#include "core/tf_endian.h"
#include "util/tf_crc32.h"

tf_status tf_writer_init(tf_writer *w, size_t cap)
{
    if (!w) return TF_ERR_INVALID_ARG;
    w->buf = tf_malloc(cap ? cap : 4096);
    if (!w->buf) return TF_ERR_NO_MEMORY;
    w->len = 0;
    w->cap = cap ? cap : 4096;
    return TF_OK;
}

tf_status tf_writer_append(tf_writer *w, const void *data, size_t n)
{
    if (!w || !data) return TF_ERR_INVALID_ARG;
    if (w->len + n > w->cap) {
        size_t nc = w->cap * 2;
        uint8_t *p;
        while (nc < w->len + n) nc *= 2;
        p = tf_realloc(w->buf, nc);
        if (!p) return TF_ERR_NO_MEMORY;
        w->buf = p;
        w->cap = nc;
    }
    memcpy(w->buf + w->len, data, n);
    w->len += n;
    return TF_OK;
}

void tf_writer_free(tf_writer *w)
{
    if (!w) return;
    tf_free(w->buf);
    memset(w, 0, sizeof(*w));
}
