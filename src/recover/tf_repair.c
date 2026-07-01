#include "tf_session_internal.h"
#include "terraflux/tf_recover.h"

extern int tf_recover_detect_truncation(tf_session *sess);
extern tf_status tf_recover_rebuild_footer(tf_session *sess, uint8_t **out, size_t *out_len);

tf_status tf_recover_attempt(tf_session *sess, tf_recover_result *result)
{
    tf_status st;
    if (!sess || !result) return TF_ERR_INVALID_ARG;
    memset(result, 0, sizeof(*result));
    result->truncated_detected = tf_recover_detect_truncation(sess);
    if (!result->truncated_detected)
        return TF_OK;
    st = tf_recover_rebuild_footer(sess, &result->buffer, &result->buffer_len);
    if (st == TF_OK) {
        result->repaired = 1;
        result->sections_recovered = 1;
    }
    return st;
}

void tf_recover_result_free(tf_recover_result *result)
{
    if (!result) return;
    tf_free(result->buffer);
    memset(result, 0, sizeof(*result));
}
