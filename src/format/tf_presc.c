#include "tf_format_internal.h"

void tf_presc_table_clear(tf_presc_table *t)
{
    if (!t) return;
    tf_free(t->zones);
    tf_free(t->vertices);
    memset(t, 0, sizeof(*t));
}

tf_status tf_presc_load(tf_bufio *io, size_t sec_len, tf_presc_table *out)
{
    uint32_t zcount, vcount, i;
    (void)sec_len;
    if (!io || !out) return TF_ERR_INVALID_ARG;
    if (tf_bufio_read_u32(io, &zcount) != TF_OK) return TF_ERR_TRUNCATED;
    if (tf_bufio_read_u32(io, &vcount) != TF_OK) return TF_ERR_TRUNCATED;
    if (zcount > 1024 || vcount > 100000) return TF_ERR_FORMAT;
    out->zones = tf_calloc(zcount, sizeof(tf_presc_zone));
    out->vertices = tf_calloc(vcount, sizeof(float));
    if ((!out->zones && zcount) || (!out->vertices && vcount)) return TF_ERR_NO_MEMORY;
    out->count = zcount;
    out->vertex_count = vcount;
    for (i = 0; i < vcount; i++) {
        if (tf_bufio_read(io, &out->vertices[i], 4) != TF_OK) goto fail;
    }
    for (i = 0; i < zcount; i++) {
        tf_presc_zone *z = &out->zones[i];
        if (tf_bufio_read_u32(io, &z->zone_id) != TF_OK) goto fail;
        if (tf_bufio_read_u32(io, &z->name_idx) != TF_OK) goto fail;
        if (tf_bufio_read(io, &z->target_rate, 4) != TF_OK) goto fail;
        if (tf_bufio_read_u32(io, &z->polygon_off) != TF_OK) goto fail;
        if (tf_bufio_read_u32(io, &z->vertex_count) != TF_OK) goto fail;
    }
    return TF_OK;
fail:
    tf_presc_table_clear(out);
    return TF_ERR_TRUNCATED;
}
