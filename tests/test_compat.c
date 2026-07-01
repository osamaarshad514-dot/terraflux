#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "terraflux/terraflux.h"

int main(int argc, char **argv)
{
    int is_v1 = 0;
    tf_session *s = NULL;
    uint8_t *mig = NULL;
    size_t mlen = 0;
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

    assert(tf_compat_detect_legacy(data, (size_t)sz, &is_v1) == TF_OK);
    assert(is_v1);

    tf_config cfg;
    tf_config_init(&cfg);
    tf_session_create(&cfg, &s);
    tf_session_open_memory(s, data, (size_t)sz);
    assert(tf_compat_migrate_v1(s, &mig, &mlen) == TF_OK);
    assert(mlen > 0);
    tf_compat_free_buffer(mig);
    tf_session_destroy(s);
    free(data);
    return 0;
}
