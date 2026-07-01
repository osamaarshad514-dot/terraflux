#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "terraflux/terraflux.h"

int main(int argc, char **argv)
{
    tf_session *s = NULL;
    tf_index *idx = NULL;
    tf_config cfg;
    FILE *f;
    long sz;
    uint8_t *data;
    size_t count;

    f = fopen(argv[1], "rb");
    fseek(f, 0, SEEK_END);
    sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    data = malloc((size_t)sz);
    fread(data, 1, (size_t)sz, f);
    fclose(f);

    tf_config_init(&cfg);
    tf_session_create(&cfg, &s);
    tf_session_open_memory(s, data, (size_t)sz);
    assert(tf_index_build(s, &idx) == TF_OK);
    assert(tf_index_entry_count(idx) > 0);
    tf_index_query_channel(idx, 1, NULL, &count);
    tf_index_destroy(idx);
    tf_session_destroy(s);
    free(data);
    return 0;
}
