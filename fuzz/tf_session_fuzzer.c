#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "terraflux/terraflux.h"

static void observer(tf_notify_event ev, const void *payload, void *user)
{
    (void)ev;
    (void)payload;
    (void)user;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    tf_config cfg;
    tf_session *sess = NULL;
    const tf_archive *arch = NULL;
    tf_index *idx = NULL;
    tf_field_info finfo;
    tf_validate_report report;
    uint32_t ch_count = 0;

    if (size < 32 || size > (1 << 20))
        return 0;

    tf_config_init(&cfg);
    cfg.build_index_on_open = (data[0] & 1);
    cfg.validate_on_open = (data[0] & 2);
    cfg.cache_capacity = 8 + (data[1] % 32);
    cfg.allow_legacy_v1 = 1;

    if (tf_session_create(&cfg, &sess) != TF_OK)
        return 0;

    tf_plugin_register(sess, observer, NULL);

    if (tf_session_open_memory(sess, data, size) != TF_OK) {
        tf_session_destroy(sess);
        return 0;
    }

    tf_session_get_archive(sess, &arch);
    (void)arch;

    tf_metadata_field_info(sess, &finfo);
    tf_metadata_channel_count(sess, &ch_count);

    if (tf_index_build(sess, &idx) == TF_OK && idx) {
        const tf_index_entry *entries = NULL;
        size_t n = 0;
        tf_index_query_time(idx, 0, UINT64_MAX, &entries, &n);
        (void)entries;
    }

    memset(&report, 0, sizeof(report));
    tf_validate_structure(sess, &report);
    tf_validate_references(sess, &report);
    tf_validate_semantic(sess, &report);
    tf_validate_report_free(&report);

    tf_cache_warm(sess);
    tf_session_reopen(sess);
    tf_session_close(sess);
    tf_session_destroy(sess);

    if (idx)
        tf_index_destroy(idx);

    return 0;
}
