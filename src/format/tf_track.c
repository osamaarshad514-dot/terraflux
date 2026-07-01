#include "tf_format_internal.h"

void tf_track_table_clear(tf_track_table *t)
{
    uint32_t i;
    if (!t) return;
    if (t->segments) {
        for (i = 0; i < t->count; i++)
            tf_free(t->segments[i].points);
    }
    tf_free(t->segments);
    memset(t, 0, sizeof(*t));
}

tf_status tf_track_load(tf_bufio *io, size_t sec_len, tf_track_table *out)
{
    uint32_t seg_count, i;
    (void)sec_len;
    if (!io || !out) return TF_ERR_INVALID_ARG;
    if (tf_bufio_read_u32(io, &seg_count) != TF_OK) return TF_ERR_TRUNCATED;
    if (seg_count > 4096) return TF_ERR_FORMAT;
    out->segments = tf_calloc(seg_count, sizeof(tf_track_segment));
    if (!out->segments) return TF_ERR_NO_MEMORY;
    out->count = seg_count;
    for (i = 0; i < seg_count; i++) {
        tf_track_segment *s = &out->segments[i];
        uint32_t j;
        if (tf_bufio_read_u32(io, &s->id) != TF_OK) goto fail;
        if (tf_bufio_read_u32(io, &s->point_count) != TF_OK) goto fail;
        if (s->point_count > 100000) goto fail;
        s->points = tf_calloc(s->point_count, sizeof(tf_track_point));
        if (!s->points && s->point_count) goto fail;
        for (j = 0; j < s->point_count; j++) {
            if (tf_bufio_read(io, &s->points[j].lat, 8) != TF_OK) goto fail;
            if (tf_bufio_read(io, &s->points[j].lon, 8) != TF_OK) goto fail;
            if (tf_bufio_read(io, &s->points[j].elevation, 4) != TF_OK) goto fail;
            if (tf_bufio_read_u64(io, &s->points[j].timestamp) != TF_OK) goto fail;
        }
    }
    return TF_OK;
fail:
    tf_track_table_clear(out);
    return TF_ERR_TRUNCATED;
}
