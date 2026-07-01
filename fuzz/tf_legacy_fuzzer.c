#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "terraflux/terraflux.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    tf_config cfg;
    tf_session *sess = NULL;
    int is_v1 = 0;
    uint8_t *migrated = NULL;
    size_t mlen = 0;

    if (size < 32 || size > (1 << 20))
        return 0;

    tf_compat_detect_legacy(data, size, &is_v1);

    tf_config_init(&cfg);
    cfg.allow_legacy_v1 = 1;
    cfg.build_index_on_open = 1;

    if (tf_session_create(&cfg, &sess) != TF_OK)
        return 0;
    if (tf_session_open_memory(sess, data, size) != TF_OK) {
        tf_session_destroy(sess);
        return 0;
    }

    if (is_v1 || tf_compat_migrate_v1(sess, &migrated, &mlen) == TF_OK) {
        tf_session *modern = NULL;
        if (migrated && mlen) {
            tf_session_create(&cfg, &modern);
            tf_session_open_memory(modern, migrated, mlen);
            tf_serialize_opts opts;
            uint8_t *out = NULL;
            size_t olen = 0;
            tf_serialize_opts_init(&opts);
            tf_serialize_summary(modern, &opts, &out, &olen);
            tf_serialize_free_buffer(out);
            tf_session_destroy(modern);
        }
        tf_compat_free_buffer(migrated);
    }

    tf_session_destroy(sess);
    return 0;
}
