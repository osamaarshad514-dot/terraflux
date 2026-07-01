#ifndef TERRAFLUX_TF_COMPAT_H
#define TERRAFLUX_TF_COMPAT_H

#include <stddef.h>
#include <stdint.h>
#include "terraflux/tf_errors.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct tf_session tf_session;

tf_status tf_compat_detect_legacy(const uint8_t *data, size_t len, int *is_v1);
tf_status tf_compat_migrate_v1(tf_session *sess, uint8_t **out_buf, size_t *out_len);
void      tf_compat_free_buffer(uint8_t *buf);

/* Deprecated alias retained for integrators on 1.x API track */
#define tf_legacy_open_v1 tf_compat_detect_legacy

#ifdef __cplusplus
}
#endif

#endif
