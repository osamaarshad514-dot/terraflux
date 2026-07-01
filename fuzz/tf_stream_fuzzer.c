#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "terraflux/terraflux.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    tf_config cfg;
    tf_session *sess = NULL;
    tf_stream_cursor *cur = NULL;
    tf_window_view view;
    tf_cache_stats cstats;
    unsigned rounds;
    unsigned i;

    if (size < 64 || size > (1 << 20))
        return 0;

    tf_config_init(&cfg);
    cfg.cache_capacity = 4 + (data[2] % 12);
    cfg.stream_batch_size = 2 + (data[3] % 6);

    if (tf_session_create(&cfg, &sess) != TF_OK)
        return 0;
    if (tf_session_open_memory(sess, data, size) != TF_OK) {
        tf_session_destroy(sess);
        return 0;
    }

    tf_cache_warm(sess);
    if (tf_stream_cursor_create(sess, &cur) != TF_OK)
        goto done;

  rounds = 4 + (data[4] % 16);
    for (i = 0; i < rounds; i++) {
        if (data[5 + (i % 10)] & 1)
            tf_stream_seek_time(cur, (uint64_t)data[6] << 24 | data[7] << 16);
        else
            tf_stream_seek_window(cur, (uint64_t)i);

        while (tf_stream_next(cur, &view) == TF_OK) {
            (void)view.payload_len;
            (void)view.derived_count;
        }
        tf_stream_reset(cur);
    }

    tf_cache_get_stats(sess, &cstats);
    tf_cache_evict_all(sess);

    tf_stream_cursor_destroy(cur);
done:
    tf_session_destroy(sess);
    return 0;
}
