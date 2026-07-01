#ifndef TERRAFLUX_TF_SESSION_H
#define TERRAFLUX_TF_SESSION_H

#include <stddef.h>
#include <stdint.h>
#include "terraflux/tf_config.h"
#include "terraflux/tf_errors.h"
#include "terraflux/tf_format.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct tf_session tf_session;
typedef struct tf_archive tf_archive;

tf_status tf_session_create(const tf_config *cfg, tf_session **out);
void      tf_session_destroy(tf_session *sess);

tf_status tf_session_open_memory(tf_session *sess, const uint8_t *data, size_t len);
tf_status tf_session_open_buffer(tf_session *sess, uint8_t *data, size_t len, int borrow);
tf_status tf_session_reopen(tf_session *sess);
tf_status tf_session_reset(tf_session *sess);
void      tf_session_close(tf_session *sess);

tf_status tf_session_get_archive(tf_session *sess, const tf_archive **out);
int       tf_session_is_open(const tf_session *sess);

#ifdef __cplusplus
}
#endif

#endif
