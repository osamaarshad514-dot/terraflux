#include "tf_format_internal.h"

void tf_window_table_clear(tf_window_table *t)
{
    if (!t) return;
    tf_free(t->windows);
    tf_free(t->payload_blob);
    memset(t, 0, sizeof(*t));
}

tf_status tf_window_load(tf_bufio *io, size_t sec_len, tf_window_table *out)
{
    uint32_t count, i, payload_size;
    size_t start;
    if (!io || !out || sec_len < 12) return TF_ERR_INVALID_ARG;
    start = tf_bufio_tell(io);
    if (tf_bufio_read_u32(io, &count) != TF_OK) return TF_ERR_TRUNCATED;
    if (count > 100000) return TF_ERR_FORMAT;
    if (tf_bufio_read_u32(io, &payload_size) != TF_OK) return TF_ERR_TRUNCATED;
    out->windows = tf_calloc(count, sizeof(tf_window_record));
    if (!out->windows) return TF_ERR_NO_MEMORY;
    out->count = count;
    for (i = 0; i < count; i++) {
        tf_window_record *w = &out->windows[i];
        if (tf_bufio_read_u64(io, &w->window_id) != TF_OK) goto fail;
        if (tf_bufio_read_u64(io, &w->start_utc) != TF_OK) goto fail;
        if (tf_bufio_read_u64(io, &w->end_utc) != TF_OK) goto fail;
        if (tf_bufio_read_u32(io, &w->channel_mask) != TF_OK) goto fail;
        if (tf_bufio_read_u32(io, &w->sample_count) != TF_OK) goto fail;
        if (tf_bufio_read_u32(io, &w->payload_off) != TF_OK) goto fail;
        if (tf_bufio_read_u32(io, &w->payload_len) != TF_OK) goto fail;
        if (tf_bufio_read_u32(io, &w->track_ref) != TF_OK) goto fail;
        if (tf_bufio_read_u32(io, &w->meta_ref) != TF_OK) goto fail;
    }
    if (payload_size > sec_len) goto fail;
    out->payload_len = payload_size;
    out->payload_blob = tf_malloc(payload_size);
    if (!out->payload_blob && payload_size) goto fail;
    if (payload_size && tf_bufio_read(io, out->payload_blob, payload_size) != TF_OK) goto fail;
    if (tf_bufio_tell(io) - start > sec_len) goto fail;
    return TF_OK;
fail:
    tf_window_table_clear(out);
    return TF_ERR_TRUNCATED;
}
