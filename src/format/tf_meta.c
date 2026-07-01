#include "tf_format_internal.h"

void tf_meta_table_clear(tf_meta_table *t)
{
    if (!t) return;
    tf_free(t->blocks);
    memset(t, 0, sizeof(*t));
}

tf_status tf_meta_load(tf_bufio *io, size_t sec_len, tf_meta_table *out)
{
    uint32_t count, i;
    (void)sec_len;
    if (!io || !out) return TF_ERR_INVALID_ARG;
    if (tf_bufio_read_u32(io, &count) != TF_OK) return TF_ERR_TRUNCATED;
    if (count > 4096) return TF_ERR_FORMAT;
    out->blocks = tf_calloc(count, sizeof(tf_meta_block));
    if (!out->blocks) return TF_ERR_NO_MEMORY;
    out->count = count;
    for (i = 0; i < count; i++) {
        if (tf_bufio_read_u32(io, &out->blocks[i].key_idx) != TF_OK) goto fail;
        if (tf_bufio_read_u32(io, &out->blocks[i].value_idx) != TF_OK) goto fail;
        if (tf_bufio_read_u32(io, &out->blocks[i].flags) != TF_OK) goto fail;
    }
    return TF_OK;
fail:
    tf_meta_table_clear(out);
    return TF_ERR_TRUNCATED;
}
