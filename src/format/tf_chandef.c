#include "tf_format_internal.h"

void tf_channel_table_clear(tf_channel_table *t)
{
    if (!t) return;
    tf_free(t->channels);
    memset(t, 0, sizeof(*t));
}

tf_status tf_chandef_load(tf_bufio *io, size_t sec_len, const tf_strtab *st, tf_channel_table *out)
{
    uint32_t count, i;
    size_t need;
    (void)st;
    if (!io || !out) return TF_ERR_INVALID_ARG;
    if (tf_bufio_read_u32(io, &count) != TF_OK) return TF_ERR_TRUNCATED;
    if (count > 256) return TF_ERR_FORMAT;
    need = 4 + count * 28;
    if (need > sec_len) return TF_ERR_TRUNCATED;
    out->channels = tf_calloc(count, sizeof(tf_channel_def));
    if (!out->channels) return TF_ERR_NO_MEMORY;
    out->count = count;
    for (i = 0; i < count; i++) {
        tf_channel_def *c = &out->channels[i];
        if (tf_bufio_read_u32(io, &c->id) != TF_OK) goto fail;
        if (tf_bufio_read_u32(io, &c->name_idx) != TF_OK) goto fail;
        if (tf_bufio_read_u32(io, &c->unit_idx) != TF_OK) goto fail;
        if (tf_bufio_read(io, &c->cal_offset, 4) != TF_OK) goto fail;
        if (tf_bufio_read(io, &c->cal_scale, 4) != TF_OK) goto fail;
        if (tf_bufio_read_u32(io, &c->rate_hz) != TF_OK) goto fail;
        if (tf_bufio_read_u32(io, &c->flags) != TF_OK) goto fail;
    }
    return TF_OK;
fail:
    tf_channel_table_clear(out);
    return TF_ERR_TRUNCATED;
}
