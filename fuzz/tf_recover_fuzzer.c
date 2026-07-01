#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "terraflux/terraflux.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    tf_config cfg;
    tf_session *sess = NULL;
    tf_recover_result result;
    tf_validate_report report;

    if (size < 32 || size > (1 << 20))
        return 0;

    tf_config_init(&cfg);
    cfg.repair_on_truncated = 1;
    cfg.allow_legacy_v1 = 1;

    if (tf_session_create(&cfg, &sess) != TF_OK)
        return 0;
    if (tf_session_open_memory(sess, data, size) != TF_OK) {
        tf_session_destroy(sess);
        return 0;
    }

    memset(&report, 0, sizeof(report));
    tf_validate_structure(sess, &report);
    tf_validate_report_free(&report);

    memset(&result, 0, sizeof(result));
    if (tf_recover_attempt(sess, &result) == TF_OK && result.buffer) {
        tf_session *reopened = NULL;
        tf_config_init(&cfg);
        tf_session_create(&cfg, &reopened);
        if (reopened) {
            tf_session_open_memory(reopened, result.buffer, result.buffer_len);
            tf_session_reopen(reopened);
            tf_session_destroy(reopened);
        }
    }
    tf_recover_result_free(&result);

    tf_session_destroy(sess);
    return 0;
}
