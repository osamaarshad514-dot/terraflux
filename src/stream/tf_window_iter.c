#include "stream/tf_stream_internal.h"
#include "tf_session_internal.h"
#include "tf_cache_internal.h"
#include "plugin/tf_plugin_internal.h"
#include "core/tf_internal.h"

static void compute_derived(tf_session *sess, uint64_t wid, const uint8_t *payload,
                            size_t plen, uint32_t samples, float **rates, size_t *rc)
{
    float *r;
    size_t i, n = samples;
    if (!rates || !rc) return;
    if (tf_derived_cache_lookup(sess->derived_cache, wid, rates, rc))
        return;
    if (n == 0) n = plen / sizeof(float);
    if (n == 0) { *rates = NULL; *rc = 0; return; }
    r = tf_malloc(n * sizeof(float));
    if (!r) { *rates = NULL; *rc = 0; return; }
    for (i = 0; i < n && i * sizeof(float) < plen; i++) {
        float v;
        memcpy(&v, payload + i * sizeof(float), sizeof(v));
        r[i] = v * 1.05f;
    }
    tf_derived_cache_store(sess->derived_cache, wid, r, n);
    *rates = r;
    *rc = n;
}

tf_status tf_stream_fill_view(tf_session *sess, const tf_window_record *rec, tf_window_view *view)
{
    const uint8_t *payload = NULL;
    size_t plen = 0;
    tf_cached_window *cw;

    if (!sess || !rec || !view) return TF_ERR_INVALID_ARG;
    memset(view, 0, sizeof(*view));
    view->window_id = rec->window_id;
    view->start_utc = rec->start_utc;
    view->end_utc = rec->end_utc;
    view->channel_mask = rec->channel_mask;
    view->sample_count = rec->sample_count;

    if (tf_window_cache_lookup(sess->window_cache, rec->window_id, &cw)) {
        payload = cw->payload_copy;
        plen = cw->payload_len;
    } else if (sess->archive) {
        tf_window_table *wt = &sess->archive->sections.windows;
        if (rec->payload_off + rec->payload_len <= wt->payload_len) {
            payload = wt->payload_blob + rec->payload_off;
            plen = rec->payload_len;
            tf_window_cache_insert(sess->window_cache, rec, payload, plen);
        }
    }

    view->payload = payload;
    view->payload_len = plen;
    compute_derived(sess, rec->window_id, payload, plen, rec->sample_count,
                    (float **)&view->derived_rates, &view->derived_count);
    return TF_OK;
}

tf_status tf_stream_next(tf_stream_cursor *cur, tf_window_view *view)
{
    tf_window_table *wt;
    tf_window_record *rec;
    if (!cur || !view) return TF_ERR_INVALID_ARG;
    if (!cur->sess || !cur->sess->archive) return TF_ERR_STATE;
    wt = &cur->sess->archive->sections.windows;
    while (cur->window_idx < wt->count) {
        rec = &wt->windows[cur->window_idx++];
        if (cur->has_seek) {
            if (rec->end_utc < cur->seek_utc) continue;
            cur->has_seek = 0;
        }
        tf_stream_fill_view(cur->sess, rec, view);
        tf_plugin_emit(cur->sess, TF_NOTIFY_WINDOW, view);
        return TF_OK;
    }
    return TF_ERR_NOT_FOUND;
}
