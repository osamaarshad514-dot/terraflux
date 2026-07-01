#ifndef TERRAFLUX_TF_STREAM_H
#define TERRAFLUX_TF_STREAM_H

#include <stddef.h>
#include <stdint.h>
#include "terraflux/tf_errors.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct tf_session tf_session;
typedef struct tf_stream_cursor tf_stream_cursor;

typedef struct tf_window_view {
    uint64_t window_id;
    uint64_t start_utc;
    uint64_t end_utc;
    uint32_t channel_mask;
    uint32_t sample_count;
    const uint8_t *payload;
    size_t payload_len;
    const float *derived_rates;
    size_t derived_count;
} tf_window_view;

tf_status tf_stream_cursor_create(tf_session *sess, tf_stream_cursor **out);
void      tf_stream_cursor_destroy(tf_stream_cursor *cur);

tf_status tf_stream_seek_time(tf_stream_cursor *cur, uint64_t utc);
tf_status tf_stream_seek_window(tf_stream_cursor *cur, uint64_t window_id);
tf_status tf_stream_next(tf_stream_cursor *cur, tf_window_view *view);
tf_status tf_stream_reset(tf_stream_cursor *cur);

#ifdef __cplusplus
}
#endif

#endif
