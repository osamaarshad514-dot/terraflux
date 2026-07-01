#ifndef TF_CACHE_INTERNAL_H
#define TF_CACHE_INTERNAL_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "core/tf_internal.h"
#include "tf_format_internal.h"

typedef struct tf_lru_node tf_lru_node;

struct tf_lru_node {
    struct tf_lru_node *prev;
    struct tf_lru_node *next;
    void *value;
};

typedef struct tf_lru_cache {
    tf_lru_node *head;
    tf_lru_node *tail;
    uint32_t     count;
    uint32_t     capacity;
    uint64_t     hits;
    uint64_t     misses;
    uint64_t     evictions;
} tf_lru_cache;

typedef struct tf_cached_window {
    uint64_t          window_id;
    tf_window_record  record;
    uint8_t          *payload_copy;
    size_t            payload_len;
    tf_lru_node      *lru;
} tf_cached_window;

typedef struct tf_derived_window {
    uint64_t window_id;
    float   *rates;
    size_t   rate_count;
} tf_derived_window;

typedef struct tf_window_cache {
    tf_lru_cache    lru;
    tf_cached_window **slots;
    uint32_t          slot_count;
} tf_window_cache;

typedef struct tf_derived_cache {
    tf_lru_cache      lru;
    tf_derived_window **entries;
    uint32_t            count;
    uint32_t            capacity;
} tf_derived_cache;

void tf_lru_init(tf_lru_cache *c, uint32_t capacity);
void tf_lru_clear(tf_lru_cache *c);
void tf_lru_touch(tf_lru_cache *c, tf_lru_node *node);
tf_lru_node *tf_lru_evict_oldest(tf_lru_cache *c);

tf_window_cache *tf_window_cache_create(uint32_t capacity);
void tf_window_cache_destroy(tf_window_cache *wc);
int  tf_window_cache_lookup(tf_window_cache *wc, uint64_t id, tf_cached_window **out);
int  tf_window_cache_insert(tf_window_cache *wc, const tf_window_record *rec,
                            const uint8_t *payload, size_t plen);

tf_derived_cache *tf_derived_cache_create(uint32_t capacity);
void tf_derived_cache_destroy(tf_derived_cache *dc);
int  tf_derived_cache_lookup(tf_derived_cache *dc, uint64_t id, float **rates, size_t *count);
int  tf_derived_cache_store(tf_derived_cache *dc, uint64_t id, float *rates, size_t count);

#endif
