#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "terraflux/terraflux.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    tf_config cfg;
    tf_session *sess = NULL;
    tf_serialize_opts opts;
    uint8_t *buf = NULL;
    size_t blen = 0;
    tf_session *sess2 = NULL;

    if (size < 48 || size > (1 << 20))
        return 0;

    tf_config_init(&cfg);
    cfg.build_index_on_open = 1;

    if (tf_session_create(&cfg, &sess) != TF_OK)
        return 0;
    if (tf_session_open_memory(sess, data, size) != TF_OK) {
        tf_session_destroy(sess);
        return 0;
    }

    tf_serialize_opts_init(&opts);
    opts.include_payload = (data[0] & 1);
    opts.include_derived = (data[0] & 2);
    opts.compact_footer = 1;

    if (tf_serialize_summary(sess, &opts, &buf, &blen) == TF_OK && buf) {
        tf_session_create(&cfg, &sess2);
        if (sess2 && tf_session_open_memory(sess2, buf, blen) == TF_OK) {
            tf_index *idx = NULL;
            tf_index_build(sess2, &idx);
            if (idx) tf_index_destroy(idx);
        }
        tf_session_destroy(sess2);
        tf_serialize_free_buffer(buf);
        buf = NULL;
    }

    if (tf_serialize_full(sess, &opts, &buf, &blen) == TF_OK) {
        tf_serialize_free_buffer(buf);
    }

    tf_session_destroy(sess);
    return 0;
}
