#ifndef TF_STREAM_INTERNAL_H
#define TF_STREAM_INTERNAL_H
#include "terraflux/tf_stream.h"
#include "terraflux/tf_errors.h"
#include "tf_format_internal.h"

struct tf_session;

struct tf_stream_cursor {
    struct tf_session *sess;
    uint32_t           window_idx;
    uint64_t           seek_utc;
    int                has_seek;
};

tf_status tf_stream_fill_view(struct tf_session *sess, const tf_window_record *rec, tf_window_view *view);
#endif
