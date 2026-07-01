#ifndef TERRAFLUX_TF_RECOVER_H
#define TERRAFLUX_TF_RECOVER_H

#include <stddef.h>
#include <stdint.h>
#include "terraflux/tf_errors.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct tf_session tf_session;

typedef struct tf_recover_result {
    int      repaired;
    int      truncated_detected;
    uint32_t sections_recovered;
    uint8_t *buffer;
    size_t   buffer_len;
} tf_recover_result;

tf_status tf_recover_attempt(tf_session *sess, tf_recover_result *result);
void      tf_recover_result_free(tf_recover_result *result);

#ifdef __cplusplus
}
#endif

#endif
