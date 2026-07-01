#ifndef TERRAFLUX_TF_INDEX_H
#define TERRAFLUX_TF_INDEX_H

#include <stddef.h>
#include <stdint.h>
#include "terraflux/tf_errors.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct tf_session tf_session;
typedef struct tf_index tf_index;

typedef struct tf_index_entry {
    uint64_t window_id;
    uint64_t start_utc;
    uint64_t end_utc;
    uint32_t channel_id;
    uint32_t section_offset;
    double   centroid_lat;
    double   centroid_lon;
} tf_index_entry;

tf_status tf_index_build(tf_session *sess, tf_index **out);
void      tf_index_destroy(tf_index *idx);

tf_status tf_index_query_time(tf_index *idx, uint64_t start, uint64_t end,
                              const tf_index_entry **entries, size_t *count);
tf_status tf_index_query_channel(tf_index *idx, uint32_t channel_id,
                                 const tf_index_entry **entries, size_t *count);
size_t    tf_index_entry_count(const tf_index *idx);

#ifdef __cplusplus
}
#endif

#endif
