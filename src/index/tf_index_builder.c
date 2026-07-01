#include "tf_index_internal.h"
#include "util/tf_coord.h"

static int cmp_time(const void *a, const void *b)
{
    const tf_index_entry *ea = a, *eb = b;
    if (ea->start_utc < eb->start_utc) return -1;
    if (ea->start_utc > eb->start_utc) return 1;
    return 0;
}

tf_status tf_index_builder_run(tf_archive *arch, tf_index **out)
{
    tf_index *idx;
    tf_window_table *wt;
    tf_track_table *tt;
    uint32_t i;
    if (!arch || !out) return TF_ERR_INVALID_ARG;
    wt = &arch->sections.windows;
    idx = tf_calloc(1, sizeof(*idx));
    if (!idx) return TF_ERR_NO_MEMORY;
    idx->capacity = wt->count ? wt->count : 1;
    idx->entries = tf_calloc(idx->capacity, sizeof(tf_index_entry));
    if (!idx->entries) { tf_free(idx); return TF_ERR_NO_MEMORY; }
    tt = &arch->sections.tracks;
    for (i = 0; i < wt->count; i++) {
        tf_index_entry *e = &idx->entries[idx->count++];
        tf_window_record *w = &wt->windows[i];
        e->window_id = w->window_id;
        e->start_utc = w->start_utc;
        e->end_utc = w->end_utc;
        e->channel_id = w->channel_mask;
        e->section_offset = w->payload_off;
        if (w->track_ref < tt->count && tt->segments[w->track_ref].point_count) {
            e->centroid_lat = tt->segments[w->track_ref].points[0].lat;
            e->centroid_lon = tt->segments[w->track_ref].points[0].lon;
        }
    }
    qsort(idx->entries, idx->count, sizeof(tf_index_entry), cmp_time);
    idx->sorted_by_time = 1;
    *out = idx;
    return TF_OK;
}

tf_status tf_index_build(tf_session *sess, tf_index **out)
{
    if (!sess || !sess->archive) return TF_ERR_STATE;
    if (sess->archive->index_ptr) {
        *out = sess->archive->index_ptr;
        return TF_OK;
    }
    return tf_index_builder_run(sess->archive, out);
}

void tf_index_destroy(tf_index *idx)
{
    if (!idx) return;
    tf_free(idx->entries);
    tf_free(idx);
}

size_t tf_index_entry_count(const tf_index *idx)
{
    return idx ? idx->count : 0;
}
