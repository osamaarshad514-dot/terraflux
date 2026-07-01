#include "tf_session_internal.h"
#include "tf_cache_internal.h"
#include "terraflux/tf_cache.h"

tf_status tf_cache_warm(tf_session *sess)
{
    tf_window_table *wt;
    uint32_t i, batch;
    if (!sess || !sess->archive) return TF_ERR_STATE;
    if (sess->warmed) return TF_OK;
    wt = &sess->archive->sections.windows;
    batch = sess->cfg.stream_batch_size;
    for (i = 0; i < wt->count && i < batch * 4; i++) {
        tf_window_record *w = &wt->windows[i];
        const uint8_t *p = NULL;
        if (w->payload_off + w->payload_len <= wt->payload_len)
            p = wt->payload_blob + w->payload_off;
        tf_window_cache_insert(sess->window_cache, w, p, w->payload_len);
    }
    sess->warmed = 1;
    return TF_OK;
}

tf_status tf_cache_evict_all(tf_session *sess)
{
    if (!sess) return TF_ERR_INVALID_ARG;
    if (sess->window_cache)
        tf_window_cache_destroy(sess->window_cache);
    if (sess->derived_cache)
        tf_derived_cache_destroy(sess->derived_cache);
    sess->window_cache = tf_window_cache_create(sess->cfg.cache_capacity);
    sess->derived_cache = tf_derived_cache_create(sess->cfg.cache_capacity / 2 + 1);
    sess->warmed = 0;
    return TF_OK;
}

tf_status tf_cache_get_stats(tf_session *sess, tf_cache_stats *stats)
{
    tf_window_cache *wc;
    if (!sess || !stats) return TF_ERR_INVALID_ARG;
    memset(stats, 0, sizeof(*stats));
    wc = sess->window_cache;
    if (!wc) return TF_OK;
    stats->hits = wc->lru.hits;
    stats->misses = wc->lru.misses;
    stats->evictions = wc->lru.evictions;
    stats->entries = wc->lru.count;
    stats->capacity = wc->lru.capacity;
    return TF_OK;
}
