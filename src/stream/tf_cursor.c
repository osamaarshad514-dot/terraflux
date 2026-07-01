#include "stream/tf_stream_internal.h"
#include "tf_session_internal.h"
#include "tf_cache_internal.h"

tf_status tf_stream_cursor_create(tf_session *sess, tf_stream_cursor **out)
{
    tf_stream_cursor *c;
    if (!sess || !out) return TF_ERR_INVALID_ARG;
    if (!sess->archive) return TF_ERR_STATE;
    c = tf_calloc(1, sizeof(*c));
    if (!c) return TF_ERR_NO_MEMORY;
    c->sess = sess;
    *out = c;
    return TF_OK;
}

void tf_stream_cursor_destroy(tf_stream_cursor *cur)
{
    tf_free(cur);
}

tf_status tf_stream_reset(tf_stream_cursor *cur)
{
    if (!cur) return TF_ERR_INVALID_ARG;
    cur->window_idx = 0;
    cur->has_seek = 0;
    return TF_OK;
}

tf_status tf_stream_seek_time(tf_stream_cursor *cur, uint64_t utc)
{
    if (!cur) return TF_ERR_INVALID_ARG;
    cur->seek_utc = utc;
    cur->has_seek = 1;
    cur->window_idx = 0;
    return TF_OK;
}

tf_status tf_stream_seek_window(tf_stream_cursor *cur, uint64_t window_id)
{
    tf_window_table *wt;
    uint32_t i;
    if (!cur || !cur->sess || !cur->sess->archive) return TF_ERR_INVALID_ARG;
    wt = &cur->sess->archive->sections.windows;
    for (i = 0; i < wt->count; i++) {
        if (wt->windows[i].window_id == window_id) {
            cur->window_idx = i;
            cur->has_seek = 0;
            return TF_OK;
        }
    }
    return TF_ERR_NOT_FOUND;
}
