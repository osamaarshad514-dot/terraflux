#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "terraflux/terraflux.h"

int main(int argc, char **argv)
{
    tf_session *s = NULL;
    tf_config cfg;
    tf_serialize_opts opts;
    uint8_t *out = NULL;
    size_t olen = 0;
    FILE *f;
    long sz;
    uint8_t *data;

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
    tf_serialize_opts_init(&opts);
    assert(tf_serialize_summary(s, &opts, &out, &olen) == TF_OK);
    assert(olen > 48);
    tf_serialize_free_buffer(out);
    tf_session_destroy(s);
    free(data);
    return 0;
}
