#include "tf_cache_internal.h"

tf_derived_cache *tf_derived_cache_create(uint32_t capacity)
{
    tf_derived_cache *dc = tf_calloc(1, sizeof(*dc));
    if (!dc) return NULL;
    tf_lru_init(&dc->lru, capacity);
    dc->capacity = capacity ? capacity : 8;
    dc->entries = tf_calloc(dc->capacity, sizeof(tf_derived_window *));
    if (!dc->entries) { tf_free(dc); return NULL; }
    return dc;
}

void tf_derived_cache_destroy(tf_derived_cache *dc)
{
    uint32_t i;
    if (!dc) return;
    for (i = 0; i < dc->count; i++) {
        if (dc->entries[i]) {
            tf_free(dc->entries[i]->rates);
            tf_free(dc->entries[i]);
        }
    }
    tf_free(dc->entries);
    tf_lru_clear(&dc->lru);
    tf_free(dc);
}

int tf_derived_cache_lookup(tf_derived_cache *dc, uint64_t id, float **rates, size_t *count)
{
    uint32_t i;
    if (!dc) return 0;
    for (i = 0; i < dc->count; i++) {
        if (dc->entries[i] && dc->entries[i]->window_id == id) {
            dc->lru.hits++;
            if (rates) *rates = dc->entries[i]->rates;
            if (count) *count = dc->entries[i]->rate_count;
            return 1;
        }
    }
    dc->lru.misses++;
    return 0;
}

int tf_derived_cache_store(tf_derived_cache *dc, uint64_t id, float *rates, size_t count)
{
    tf_derived_window *dw;
    if (!dc) return 0;
    if (dc->count >= dc->capacity) {
        tf_lru_evict_oldest(&dc->lru);
        if (dc->count) dc->count--;
        if (dc->entries[0]) {
            tf_free(dc->entries[0]->rates);
            tf_free(dc->entries[0]);
        }
        memmove(&dc->entries[0], &dc->entries[1],
                (dc->capacity - 1) * sizeof(dc->entries[0]));
        dc->entries[dc->capacity - 1] = NULL;
    }
    dw = tf_calloc(1, sizeof(*dw));
    if (!dw) return 0;
    dw->window_id = id;
    dw->rates = rates;
    dw->rate_count = count;
    dc->entries[dc->count++] = dw;
    dc->lru.count++;
    return 1;
}
