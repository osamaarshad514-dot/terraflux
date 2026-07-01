#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "terraflux/terraflux.h"

int main(int argc, char **argv)
{
    tf_config cfg;
    tf_session *s = NULL;
    tf_stream_cursor *c = NULL;
    tf_window_view v;
    FILE *f;
    long sz;
    uint8_t *data;

    assert(argc > 1);
    f = fopen(argv[1], "rb");
    fseek(f, 0, SEEK_END);
    sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    data = malloc((size_t)sz);
    fread(data, 1, (size_t)sz, f);
    fclose(f);

    tf_config_init(&cfg);
    cfg.cache_capacity = 4;
    tf_session_create(&cfg, &s);
    tf_session_open_memory(s, data, (size_t)sz);
    tf_cache_warm(s);
    tf_stream_cursor_create(s, &c);
    while (tf_stream_next(c, &v) == TF_OK) {
        (void)v.payload_len;
    }
    tf_stream_cursor_destroy(c);
    tf_session_destroy(s);
    free(data);
    return 0;
}
