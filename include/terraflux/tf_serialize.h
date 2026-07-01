#ifndef TERRAFLUX_TF_SERIALIZE_H
#define TERRAFLUX_TF_SERIALIZE_H

#include <stddef.h>
#include <stdint.h>
#include "terraflux/tf_errors.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct tf_session tf_session;

typedef struct tf_serialize_opts {
    int      include_payload;
    int      include_derived;
    int      compact_footer;
    uint16_t target_version;
} tf_serialize_opts;

void tf_serialize_opts_init(tf_serialize_opts *opts);

tf_status tf_serialize_summary(tf_session *sess, const tf_serialize_opts *opts,
                               uint8_t **out_buf, size_t *out_len);
tf_status tf_serialize_full(tf_session *sess, const tf_serialize_opts *opts,
                            uint8_t **out_buf, size_t *out_len);
void      tf_serialize_free_buffer(uint8_t *buf);

#ifdef __cplusplus
}
#endif

#endif
