#include <stdio.h>
#include <stdlib.h>
#include "terraflux/terraflux.h"

int main(int argc, char **argv)
{
    tf_config cfg;
    tf_session *sess = NULL;
    tf_stream_cursor *cur = NULL;
    tf_window_view view;
    FILE *f;
    long sz;
    uint8_t *data;

    if (argc < 2) return 1;

    f = fopen(argv[1], "rb");
    fseek(f, 0, SEEK_END);
    sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    data = malloc((size_t)sz);
    fread(data, 1, (size_t)sz, f);
    fclose(f);

    tf_config_init(&cfg);
    cfg.cache_capacity = 8;
    tf_session_create(&cfg, &sess);
    tf_session_open_memory(sess, data, (size_t)sz);
    tf_cache_warm(sess);
    tf_stream_cursor_create(sess, &cur);

    while (tf_stream_next(cur, &view) == TF_OK) {
        printf("window %llu samples=%u payload=%zu\n",
               (unsigned long long)view.window_id,
               view.sample_count, view.payload_len);
    }

    tf_stream_cursor_destroy(cur);
    tf_session_destroy(sess);
    free(data);
    return 0;
}
