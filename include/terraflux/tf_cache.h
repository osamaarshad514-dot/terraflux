#ifndef TERRAFLUX_TF_CACHE_H
#define TERRAFLUX_TF_CACHE_H

#include <stddef.h>
#include <stdint.h>
#include "terraflux/tf_errors.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct tf_session tf_session;
typedef struct tf_cache_stats {
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint32_t entries;
    uint32_t capacity;
} tf_cache_stats;

tf_status tf_cache_warm(tf_session *sess);
tf_status tf_cache_evict_all(tf_session *sess);
tf_status tf_cache_get_stats(tf_session *sess, tf_cache_stats *stats);

#ifdef __cplusplus
}
#endif

#endif
